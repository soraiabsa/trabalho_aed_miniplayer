#include "player.h"
#include "pilha.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao privada. Duas pilhas independentes da M06, sem acesso a nos:
 *   historico: musicas ja tocadas (topo = a mais recente antes da atual)
 *   avanco:    musicas "desfeitas" por player_anterior (topo = proxima a avancar)
 * Invariante: nenhuma pilha guarda NULL; atual == NULL implica pilhas vazias. */
struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));

    if (p == NULL) {
        return NULL;
    }

    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();

    if (p->historico == NULL || p->avanco == NULL) {
        pilha_destruir(p->historico, NULL); /* aceitam NULL: libera so o que existe */
        pilha_destruir(p->avanco, NULL);
        free(p);
        return NULL;
    }

    return p;
}

/* Esvazia uma pilha sem liberar as musicas (sao emprestadas). O(k). */
static void esvaziar(t_pilha *pilha) {
    while (pilha_desempilhar(pilha) != NULL) {
        /* so descarta as referencias */
    }
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }

    if (p->atual == m) {
        return 1; /* mesma referencia: nada muda (preserva o avanco) */
    }

    if (p->atual != NULL && !pilha_empilhar(p->historico, p->atual)) {
        return 0; /* falhou antes de qualquer alteracao */
    }

    p->atual = m;
    esvaziar(p->avanco); /* nova ramificacao invalida o "avancar" anterior */

    return 1;
}

/* Move a atual para `destino` e recupera o topo de `origem`.
 * Consulta o topo antes de remover e so efetiva depois do empilhamento
 * bem-sucedido, para que uma falha deixe o estado intacto. */
static int transferir(t_player *p, t_pilha *origem, t_pilha *destino) {
    t_musica *proxima = pilha_topo(origem);

    if (proxima == NULL) {
        return 0;
    }

    if (!pilha_empilhar(destino, p->atual)) {
        return 0;
    }

    pilha_desempilhar(origem);
    p->atual = proxima;

    return 1;
}

int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    return transferir(p, p->historico, p->avanco);
}

int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    return transferir(p, p->avanco, p->historico);
}

t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }

    return p->atual;
}

void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }

    pilha_destruir(p->historico, NULL); /* NULL: musicas pertencem a biblioteca */
    pilha_destruir(p->avanco, NULL);
    free(p);
}
