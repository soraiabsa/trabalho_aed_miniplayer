#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao privada. Duas pilhas independentes da M06 e a fila da M08, sem
 * acesso a nos:
 *   historico: musicas ja tocadas (topo = a mais recente antes da atual)
 *   avanco:    musicas "desfeitas" por player_anterior (topo = proxima a avancar)
 *   fila:      musicas enfileiradas (frente = proxima a ser reproduzida)
 * Invariante: nenhuma pilha nem a fila guarda NULL; atual == NULL implica pilhas
 * vazias (a fila pode ter entradas). */
struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));

    if (p == NULL) {
        return NULL;
    }

    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    p->fila = fila_criar();

    if (p->historico == NULL || p->avanco == NULL || p->fila == NULL) {
        pilha_destruir(p->historico, NULL); /* aceitam NULL: libera so o que existe */
        pilha_destruir(p->avanco, NULL);
        fila_destruir(p->fila, NULL);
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

int player_enfileirar(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }

    return fila_enfileirar(p->fila, m);
}

t_musica *player_proxima(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }

    return fila_frente(p->fila);
}

/* Consulta a frente antes de retirar e so desenfileira depois que
 * player_reproduzir teve sucesso: uma falha deixa fila e estado intactos.
 * fila_desenfileirar nao aloca, portanto nao falha depois da reproducao. */
int player_proximo(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    t_musica *proxima = fila_frente(p->fila);

    if (proxima == NULL) {
        return 0;
    }

    if (!player_reproduzir(p, proxima)) {
        return 0;
    }

    fila_desenfileirar(p->fila);

    return 1;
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
    fila_destruir(p->fila, NULL);
    free(p);
}
