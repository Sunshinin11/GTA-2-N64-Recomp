/* LZ4 (formato de bloco), so o necessario: usado pelo disco (desmonta) e pelo cartao (monta e desmonta) */
#ifndef LZ64_H
#define LZ64_H
#include <stdint.h>
#include <string.h>
/* devolve os bytes escritos, ou -1 se os dados estiverem estragados */
static inline int lz_solta(uint8_t *d0, int max, const uint8_t *s, int n) {
    uint8_t *d = d0, *df = d0 + max; const uint8_t *sf = s + n;
    while (s < sf) {
        int t = *s++, l = t >> 4, b;
        if (l == 15) do { if (s >= sf) return -1; b = *s++; l += b; } while (b == 255);
        if (l > sf - s || l > df - d) return -1;
        memcpy(d, s, l); d += l; s += l;
        if (s >= sf || d == df) break;                                                  /* pode sobrar um byte de alinhamento */
        if (sf - s < 2) return -1;
        int o = s[0] | s[1] << 8, m = (t & 15) + 4; s += 2;
        if (m == 19) do { if (s >= sf) return -1; b = *s++; m += b; } while (b == 255);
        if (!o || o > d - d0 || m > df - d) return -1;
        const uint8_t *q = d - o;
        if (o >= 8) { while (m >= 8) { uint64_t v; memcpy(&v, q, 8); memcpy(d, &v, 8); d += 8; q += 8; m -= 8; } }
        else if (o == 1) { memset(d, *q, m); d += m; continue; }
        while (m--) *d++ = *q++;
    }
    return d - d0;
}
#define LZ_MAX(n) ((n) + (n) / 255 + 16)
static inline uint8_t *lz_conta(uint8_t *d, int v) { for (; v >= 255; v -= 255) *d++ = 255; *d++ = v; return d; }
/* d precisa de LZ_MAX(n). prof: quantas repeticoes antigas olhar; ant: n inteiros de trabalho, tab: 4096 */
static inline int lz_aperta(uint8_t *d0, const uint8_t *s, int n, int32_t *tab, int32_t *ant, int prof) {
    uint8_t *d = d0; int i = 0, a = 0;
    for (int k = 0; k < 4096; k++) tab[k] = -1;
#define LZ_H(p) (((uint32_t)(s[p] | s[(p) + 1] << 8 | s[(p) + 2] << 16 | (uint32_t)s[(p) + 3] << 24) * 2654435761u) >> 20)
    while (i < n - 12) {
        int h = LZ_H(i), c = tab[h], bm = 0, bo = 0;
        for (int k = 0; c >= 0 && i - c < 65536 && k < prof; k++, c = ant[c]) {
            if (s[c + bm] != s[i + bm]) continue;
            int m = 0; while (i + m < n - 5 && s[c + m] == s[i + m]) m++;
            if (m > bm) { bm = m; bo = i - c; if (i + bm >= n - 5) break; }
        }
        ant[i] = tab[h]; tab[h] = i;
        if (bm < 4) { i++; continue; }
        int l = i - a, m = bm - 4; *d++ = (l < 15 ? l : 15) << 4 | (m < 15 ? m : 15);
        if (l >= 15) d = lz_conta(d, l - 15);
        memcpy(d, s + a, l); d += l; *d++ = bo; *d++ = bo >> 8;
        if (m >= 15) d = lz_conta(d, m - 15);
        for (int k = 1; k < bm && i + k < n - 12; k++) { int g = LZ_H(i + k); ant[i + k] = tab[g]; tab[g] = i + k; }
        i += bm; a = i;
    }
#undef LZ_H
    int l = n - a; *d++ = (l < 15 ? l : 15) << 4;
    if (l >= 15) d = lz_conta(d, l - 15);
    memcpy(d, s + a, l); return d + l - d0;
}
#endif
