#ifndef PLAYER_H
#define PLAYER_H
#include "musica.h"

/* Controlador de navegacao (M07). Representacao opaca em player.c.
 * O player apenas REFERENCIA musicas: quem as possui (biblioteca/chamador) e
 * responsavel por libera-las, e so depois de nao serem mais referenciadas. */
typedef struct player t_player;

/* Cria controlador sem musica atual e com historico/avanco vazios. NULL em falha. */
t_player *player_criar(void);
/* Seleciona m. 1 = sucesso, 0 = erro (p ou m NULL, ou falta de memoria; estado
 * preservado). Se ja for a atual: sucesso sem alteracao. Caso contrario empilha a
 * atual no historico e esvazia o avanco. */
int player_reproduzir(t_player *p, t_musica *m);
/* Volta a musica anterior. 0 se historico vazio ou p NULL (sem alteracao). */
int player_anterior(t_player *p);
/* Avanca (simetrico de anterior). 0 se avanco vazio ou p NULL. */
int player_avancar(t_player *p);
/* Musica atual, ou NULL se nao houver ou p == NULL. */
t_musica *player_atual(const t_player *p);
/* Libera as duas pilhas e o controlador; NUNCA as musicas. Aceita NULL. */
void player_destruir(t_player *p);
#endif
