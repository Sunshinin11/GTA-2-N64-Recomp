/* cartao64: save no Controller Pak, o memory card do N64. Cada save e uma nota comum, visivel no gerenciador de qualquer jogo; nada fica no cartucho.
 * O save e comprimido, tem conferencia de dados e, havendo espaco, o antigo so e apagado depois que o novo esta inteiro no cartao. */
#ifndef CARTAO64_H
#define CARTAO64_H
#include <stdint.h>
#include <stdbool.h>
enum { CARTAO_OK = 0, CARTAO_SEM = -1, CARTAO_SEM_FORMATO = -2, CARTAO_DEFEITO = -3, CARTAO_CHEIO = -4, CARTAO_NAO_HA = -5, CARTAO_ESTRAGADO = -6 };
typedef struct { char nome[24]; int bytes; } CartaoSave;            /* nome dado pelo jogo e tamanho original */
void cartao_init(const char *codigo);                               /* codigo de 4 letras do seu port, ex.: "SOTN" */
int cartao_estado(int porta);                                       /* CARTAO_OK, _SEM, _SEM_FORMATO ou _DEFEITO */
int cartao_livre(int porta);                                        /* bytes livres (ja comprimidos), ou erro */
int cartao_grava(int porta, const char *nome, const void *d, int n);
int cartao_le(int porta, const char *nome, void *d, int max);       /* bytes lidos, ou erro */
int cartao_apaga(int porta, const char *nome);
int cartao_lista(int porta, CartaoSave *l, int max);                /* quantos saves deste jogo, ou erro */
int cartao_formata(int porta);                                      /* APAGA TUDO, inclusive de outros jogos: so com o sim do jogador */
#endif
