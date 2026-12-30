#include <libdragon.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include "cartao64.h"
#include "lz64.h"
#define MNT "cartao:/"
/* todo save fica em duas notas possiveis, .1 e .2: a mais nova que estiver inteira e a que vale */
typedef struct { char id[4]; uint32_t vez, bytes, preso, soma; char nome[24]; } Cab;        /* preso == bytes: guardado sem comprimir */
static char s_cod[5] = "PS1X";
void cartao_init(const char *c) { for (int i = 0; i < 4; i++) s_cod[i] = c && c[i] ? c[i] >= 'a' && c[i] <= 'z' ? c[i] - 32 : c[i] : 'X'; }
static uint32_t soma(const void *p, int n, uint32_t h) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 0x01000193; return h; }
static int monta(int p) {
    if (p < 0 || p > 3) return CARTAO_SEM;
    joypad_poll(); if (joypad_get_accessory_type(p) != JOYPAD_ACCESSORY_TYPE_CONTROLLER_PAK) return CARTAO_SEM;
    errno = 0; if (cpakfs_mount(p, MNT) >= 0) return 0;
    return errno == ENODEV ? CARTAO_SEM_FORMATO : CARTAO_DEFEITO;
}
/* o cartao aceita 16 letras maiusculas, numeros e poucos sinais: 9 do nome do jogo e 7 de conferencia, para nomes parecidos nao se misturarem */
static void nota(char *b, const char *nome, int c) {
    char v[10]; int n = 0, i = 0; const char *t = strlen(nome) > 12 && nome[6] == '-' ? nome + 12 : nome;    /* nome do PS1: "BASLUS-00067ABC", vale o que vem depois do codigo */
    for (; t[i] && n < 9; i++) { char k = t[i] >= 'a' && t[i] <= 'z' ? t[i] - 32 : t[i]; if ((k >= 'A' && k <= 'Z') || (k >= '0' && k <= '9')) v[n++] = k; }
    v[n] = 0; sprintf(b, MNT "%s.64-%s%s%07lX.%d", s_cod, v, n && n < 9 ? " " : "", (unsigned long)(soma(nome, strlen(nome), 0x811C9DC5) & 0xFFFFFFF), c + 1);
}
static FILE *abre(const char *b, const char *m) { FILE *f = fopen(b, m); if (f) setvbuf(f, NULL, _IONBF, 0); return f; }
/* cabecalho e dados de uma nota; NULL se faltar ou estiver incompleta (*r diz qual). so_cab: nao confere os dados */
static uint8_t *pega(const char *b, Cab *c, int *r, bool so_cab) {
    FILE *f = abre(b, "rb"); if (!f) { *r = CARTAO_NAO_HA; return NULL; }
    uint8_t *t = NULL; *r = CARTAO_ESTRAGADO;
    if (fread(c, 1, sizeof *c, f) == sizeof *c && !memcmp(c->id, "C64S", 4) && c->preso <= 32768 && c->preso <= c->bytes && c->bytes < 1 << 20 && (t = malloc(c->preso + 1)) && !so_cab)
        if (fread(t, 1, c->preso, f) != c->preso || soma(t, c->preso, c->vez ^ c->bytes) != c->soma) { free(t); t = NULL; }
    fclose(f); if (t) { c->nome[23] = 0; *r = 0; } return t;
}
static int paginas(int n) { return (n + 255) / 256; }

int cartao_estado(int p) { int r = monta(p); if (!r) cpakfs_unmount(p); return r; }
int cartao_livre(int p) {
    int r = monta(p); if (r) return r;
    cpakfs_stats_t s; r = cpakfs_get_stats(p, &s) < 0 ? CARTAO_DEFEITO : 0;
    if (!r && s.notes.used < s.notes.total) { r = (int)(s.pages.total - s.pages.used) * 256 - (int)sizeof(Cab); if (r < 0) r = 0; }
    cpakfs_unmount(p); return r;
}
int cartao_grava(int p, const char *nome, const void *d, int n) {
    if (n <= 0 || n >= 1 << 20) return CARTAO_CHEIO;
    uint8_t *t = malloc(sizeof(Cab) + LZ_MAX(n)); int32_t *w = malloc((4096 + n) * 4); if (!t || !w) { free(t); free(w); return CARTAO_DEFEITO; }
    Cab *c = (Cab *)t, v; memset(c, 0, sizeof *c); memcpy(c->id, "C64S", 4); snprintf(c->nome, sizeof c->nome, "%s", nome);
    c->bytes = n; c->preso = lz_aperta(t + sizeof *c, d, n, w, w + 4096, 64); free(w); if (c->preso >= n) { c->preso = n; memcpy(t + sizeof *c, d, n); }
    int r = monta(p); if (r) { free(t); return r; }
    char b[2][48]; int pg[2] = { 0, 0 }, novo = -1; uint32_t vez[2] = { 0, 0 };
    for (int i = 0; i < 2; i++) {
        int e; nota(b[i], nome, i); uint8_t *q = pega(b[i], &v, &e, false); if (q) { vez[i] = v.vez; free(q); }
        FILE *f = e == CARTAO_NAO_HA ? NULL : abre(b[i], "rb"); if (f) { fseek(f, 0, SEEK_END); pg[i] = paginas(ftell(f)); if (!pg[i]) pg[i] = 1; fclose(f); }
    }
    int vale = vez[0] >= vez[1] ? 0 : 1, m = sizeof *c + c->preso, pr = paginas(m); novo = vez[vale] ? !vale : 0;
    c->vez = vez[vale] + 1; c->soma = soma(t + sizeof *c, c->preso, c->vez ^ c->bytes);
    if (pg[novo]) { remove(b[novo]); pg[novo] = 0; }                                   /* resto de uma gravacao interrompida */
    cpakfs_stats_t s; if (cpakfs_get_stats(p, &s) < 0) r = CARTAO_DEFEITO;
    else {
        int l = s.pages.total - s.pages.used, nt = s.notes.total - s.notes.used;
        if (vez[vale] && (l < pr || !nt)) {                                            /* nao cabem os dois: so troca se o novo couber no lugar do antigo */
            if (l + pg[vale] < pr) r = CARTAO_CHEIO; else { remove(b[vale]); vez[vale] = 0; }
        } else if (l < pr || !nt) r = CARTAO_CHEIO;
    }
    if (!r) {
        FILE *f = abre(b[novo], "wb");
        if (!f) r = CARTAO_DEFEITO;
        else { if ((int)fwrite(t, 1, m, f) != m) r = CARTAO_DEFEITO; if (fclose(f)) r = CARTAO_DEFEITO; }
        if (!r) { int e; uint8_t *q = pega(b[novo], &v, &e, false); if (!q || v.soma != c->soma) r = CARTAO_DEFEITO; free(q); }      /* le de volta antes de apagar o antigo */
        if (r) remove(b[novo]); else if (vez[vale]) remove(b[vale]);
    }
    if (cpakfs_unmount(p) < 0 && !r) r = CARTAO_DEFEITO;
    free(t); return r;
}
int cartao_le(int p, const char *nome, void *d, int max) {
    int r = monta(p), e[2]; if (r) return r;
    Cab c[2]; uint8_t *q[2]; for (int i = 0; i < 2; i++) { char b[48]; nota(b, nome, i); q[i] = pega(b, &c[i], &e[i], false); }
    cpakfs_unmount(p); int k = q[0] && (!q[1] || c[0].vez >= c[1].vez) ? 0 : 1;
    if (!q[k]) r = e[0] == CARTAO_ESTRAGADO || e[1] == CARTAO_ESTRAGADO ? CARTAO_ESTRAGADO : CARTAO_NAO_HA;
    else if ((int)c[k].bytes > max) r = CARTAO_ESTRAGADO;
    else { r = c[k].bytes; if (c[k].preso == c[k].bytes) memcpy(d, q[k], r); else if (lz_solta(d, r, q[k], c[k].preso) != r) r = CARTAO_ESTRAGADO; }
    free(q[0]); free(q[1]); return r;
}
int cartao_apaga(int p, const char *nome) {
    int r = monta(p), n = 0; if (r) return r;
    for (int i = 0; i < 2; i++) { char b[48]; nota(b, nome, i); if (!remove(b)) n++; }
    if (cpakfs_unmount(p) < 0) return CARTAO_DEFEITO;
    return n ? 0 : CARTAO_NAO_HA;
}
int cartao_lista(int p, CartaoSave *l, int max) {
    int r = monta(p), n = 0; if (r) return r;
    dir_t d; for (int e = dir_findfirst(MNT, &d); !e; e = dir_findnext(MNT, &d)) {
        if (strncmp(d.d_name, s_cod, 4) || strncmp(d.d_name + 4, ".64-", 4)) continue;
        char b[80]; Cab c; int q; snprintf(b, sizeof b, MNT "%.60s", d.d_name); uint8_t *t = pega(b, &c, &q, true); if (!t) continue;
        free(t); int i = 0; while (i < n && strcmp(l[i].nome, c.nome)) i++;
        if (i == n && n < max) { memcpy(l[n].nome, c.nome, 24); l[n++].bytes = c.bytes; }
    }
    cpakfs_unmount(p); return n;
}
int cartao_formata(int p) {
    joypad_poll(); if (p < 0 || p > 3 || joypad_get_accessory_type(p) != JOYPAD_ACCESSORY_TYPE_CONTROLLER_PAK) return CARTAO_SEM;
    return cpakfs_format(p, false) >= 0 ? 0 : CARTAO_DEFEITO;
}
