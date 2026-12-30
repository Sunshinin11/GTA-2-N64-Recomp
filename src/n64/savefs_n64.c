// Save files in the Controller Pak, the memory card of the N64. Nothing is kept in the cartridge.
//
// A pak only holds 16 notes, for all the games, and the engine makes a file for each of its 8 players the first time it runs. So the players, the
// high scores and the options share one note, PLAYERS, and each saved game has its own. The pak manager of any game can see and erase them.
// pak/cartao64.c does the rest: the data is compressed and checked, and the previous version is only erased once the new one has been read back, if
// there is room for both.
//
// The pak is looked for in the four controllers: with a Rumble Pak in the first one, it can be in another.
// ramfs_n64.cpp is the only user of the files.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <libdragon.h>
#include "savefs_n64.h"
#include "pak/cartao64.h"

#define MAX_FILES 24 /* 8 players, 8 saved games, the high scores and the options */
#define ROOM_NEEDED (12 * 256) /* the players and a saved game, twice while they are replaced */
#define GROUP_NOTE "PLAYERS"
#define GROUP_SIZE 6144 /* 8 x 126 bytes, the high scores (3360) and the options */
#define ALIGN4(x) (((x) + 3u) & ~3u)

typedef struct { char name[40]; uint32_t size; } head_t; /* in the group: this, then the data */
typedef struct { char name[40]; uint32_t size; } file_t;
static file_t g_files[MAX_FILES];
static int g_nfiles;
static int g_port = -1;
static uint8_t g_group[GROUP_SIZE] __attribute__((aligned(8)));
static uint32_t g_group_used;
static int g_group_dirty;

/* the name of a note has 23 letters at most: "rom:/player/plyslot0.svg" is kept as "plyslot0.svg" */
static const char kFolder[] = "rom:/player/";
static int is_game(const char *name) { const size_t n = strlen(name); return n > 4 && strcmp(name + n - 4, ".svg") == 0; }
static const char *note_name(const char *name) { return strncmp(name, kFolder, sizeof(kFolder) - 1) == 0 ? name + sizeof(kFolder) - 1 : name; }

static void add_file(const char *folder, const char *name, uint32_t size)
{
    if (g_nfiles >= MAX_FILES) return;
    char *to = g_files[g_nfiles].name;
    if (strlen(folder) + strlen(name) >= sizeof(g_files[0].name)) return;
    strcpy(to, folder);
    strcat(to, name);
    g_files[g_nfiles++].size = size;
}
static head_t *group_find(const char *name)
{
    for (uint32_t at = 0; at + sizeof(head_t) <= g_group_used; ) {
        head_t *h = (head_t *)(g_group + at);
        if (strncmp(h->name, name, sizeof(h->name)) == 0) return h;
        at += sizeof(head_t) + ALIGN4(h->size);
    }
    return NULL;
}

/* what there is in a pak of ours; the number of notes, or negative */
static int read_pak(int port)
{
    CartaoSave notes[16];
    const int n = cartao_lista(port, notes, 16);
    g_nfiles = 0;
    g_group_used = 0;
    g_group_dirty = 0;
    for (int i = 0; i < n; ++i) {
        if (strcmp(notes[i].nome, GROUP_NOTE) != 0) { add_file(kFolder, notes[i].nome, (uint32_t)notes[i].bytes); continue; }
        const int got = cartao_le(port, GROUP_NOTE, g_group, GROUP_SIZE);
        for (uint32_t at = 0; got > 0 && at + sizeof(head_t) <= (uint32_t)got; ) {
            const head_t *h = (const head_t *)(g_group + at);
            if (h->name[sizeof(h->name) - 1] || h->size > (uint32_t)got - at - sizeof(head_t)) break;
            add_file("", h->name, h->size);
            at += sizeof(head_t) + ALIGN4(h->size);
            g_group_used = at;
        }
    }
    return n;
}

/* The first controller with a pak that can be used, preferring one that already has our saves; else the best reason there is none */
static int find_pak(void)
{
    int best = CARTAO_SEM, port = -1;
    for (int p = 0; p < 4; ++p) {
        const int s = cartao_estado(p);
        if (s == CARTAO_OK) {
            if (read_pak(p) > 0) { g_port = p; return CARTAO_OK; }
            if (port < 0) port = p;
        } else if (s != CARTAO_SEM && best == CARTAO_SEM) { best = s; g_port = p; }
    }
    if (port < 0) return best;
    g_port = port;
    const int room = cartao_livre(port);
    return room >= ROOM_NEEDED ? CARTAO_OK : room >= 0 ? CARTAO_CHEIO : room;
}

static void wait_accessories(void)
{
    /* what is in a controller is only known some reads after it is plugged in */
    for (int i = 0; i < 25; ++i) {
        joypad_poll();
        wait_ms(20);
        int unknown = 0;
        for (int p = 0; p < 4; ++p) unknown |= joypad_get_accessory_type(p) == JOYPAD_ACCESSORY_TYPE_UNKNOWN;
        if (i >= 5 && !unknown) break;
    }
}

static joypad_buttons_t show_page(const char *text)
{
    extern int gta2_n64_debug_font(void); /* intro_n64.c */
    rdpq_init();
    const int font = gta2_n64_debug_font();
    for (int i = 0; ; ++i) {
        surface_t *disp = display_get();
        rdpq_attach_clear(disp, NULL);
        rdpq_set_mode_standard();
        rdpq_text_print(&(rdpq_textparms_t){ .width = 272, .wrap = WRAP_WORD }, font, 24, 48, text);
        rdpq_detach_show();
        joypad_poll();
        const joypad_buttons_t b = joypad_get_buttons_pressed(JOYPAD_PORT_1);
        if (i > 5 && b.raw) return b;
    }
}

/* Not translated: the language is one of the things the pak keeps */
void gta2_savefs_ask(void)
{
    static const char kKeys[] = "\n\n\nA: try again / tentar de novo\n\nB: play without saving / jogar sem salvar";
    char text[640];
    cartao_init("GTA2");
    wait_accessories();
    for (;;) {
        const int s = find_pak();
        if (s == CARTAO_OK) return;
        const char *why = s == CARTAO_SEM ? "NO CONTROLLER PAK\n\nThe game saves in a Controller Pak, in any of the controllers.\n\nO jogo salva no memory card (Controller Pak), em qualquer um dos controles."
            : s == CARTAO_SEM_FORMATO ? "CONTROLLER PAK NOT FORMATTED\n\nC-UP: format it. This ERASES everything in it.\n\nC-CIMA: formatar. Isso APAGA tudo o que tiver nele."
            : s == CARTAO_CHEIO ? "CONTROLLER PAK FULL\n\nThe game needs 12 free pages.\n\nO jogo precisa de 12 paginas livres."
            : "CONTROLLER PAK ERROR\n\nTake it out and put it back.\n\nTire e coloque de novo.";
        snprintf(text, sizeof(text), "%s%s", why, kKeys);
        const joypad_buttons_t b = show_page(text);
        if (b.b) { g_port = -1; return; } /* not Start, which skips the intro just before */
        if (b.c_up && s == CARTAO_SEM_FORMATO) {
            snprintf(text, sizeof(text), "ERASE THE CONTROLLER PAK %d?\n\nAPAGAR TUDO DO MEMORY CARD %d?\n\n\nZ + A: yes / sim\n\nB: no / nao", g_port + 1, g_port + 1);
            for (;;) {
                const joypad_buttons_t c = show_page(text);
                if (c.b) break;
                if (c.a && joypad_get_buttons_held(JOYPAD_PORT_1).z) { cartao_formata(g_port); break; }
            }
        }
        wait_accessories();
    }
}

int gta2_savefs_init(void)
{
    debugf("savefs: Controller Pak %d, %d files\n", g_port + 1, g_nfiles);
    return g_port >= 0;
}

int gta2_savefs_count(void) { return g_nfiles; }
uint32_t gta2_savefs_size(int i) { return g_files[i].size; }
const char *gta2_savefs_name(int i) { return g_files[i].name; }

int gta2_savefs_load(const char *name, void *dst, uint32_t len)
{
    if (is_game(name)) return cartao_le(g_port, note_name(name), dst, (int)len) == (int)len ? 0 : -1;
    const head_t *h = group_find(name);
    if (!h || h->size != len) return -1;
    memcpy(dst, h + 1, len);
    return 0;
}

static int save_note(const char *note, const void *data, uint32_t len)
{
    if (cartao_estado(g_port) == CARTAO_SEM) return SAVEFS_NO_PAK; /* before compressing anything */
    const int r = cartao_grava(g_port, note, data, (int)len);
    debugf("savefs: %s, %lu bytes: %d\n", note, (unsigned long)len, r);
    return r == CARTAO_OK ? SAVEFS_OK : r == CARTAO_SEM ? SAVEFS_NO_PAK : r == CARTAO_CHEIO ? SAVEFS_FULL : SAVEFS_ERROR;
}

int gta2_savefs_store(const char *name, const void *data, uint32_t len)
{
    if (is_game(name)) return save_note(note_name(name), data, len);
    head_t *h = group_find(name);
    if (h && h->size == len && memcmp(h + 1, data, len) == 0) return SAVEFS_OK; /* the engine writes the same again quite often */
    if (h && h->size != len) { /* taken out, to go last with its new size */
        const uint32_t n = sizeof(head_t) + ALIGN4(h->size), at = (uint32_t)((uint8_t *)h - g_group);
        memmove(h, (uint8_t *)h + n, g_group_used - at - n);
        g_group_used -= n;
        h = NULL;
    }
    if (!h) {
        const uint32_t n = sizeof(head_t) + ALIGN4(len);
        if (strlen(name) >= sizeof(h->name) || g_group_used + n > GROUP_SIZE) return SAVEFS_ERROR;
        h = (head_t *)(g_group + g_group_used);
        memset(h, 0, n);
        strcpy(h->name, name);
        h->size = len;
        g_group_used += n;
    }
    memcpy(h + 1, data, len);
    g_group_dirty = 1;
    return SAVEFS_OK;
}

int gta2_savefs_pending(void) { return g_group_dirty; }
int gta2_savefs_flush(void)
{
    if (!g_group_dirty) return SAVEFS_OK;
    const int r = save_note(GROUP_NOTE, g_group, g_group_used);
    if (r == SAVEFS_OK) g_group_dirty = 0;
    return r;
}
