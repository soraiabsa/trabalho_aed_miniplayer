#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao privada: a fila COMPOE uma lista. Frente = inicio da lista;
 * enfileirar insere no fim. Nenhum no ou campo de t_lse e acessado aqui. */
struct fila { t_lse *lista; };

/* M08: cria fila vazia. NULL em falha; libera alocacao parcial. */
t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof(t_fila));

    if (f == NULL) {
        return NULL;
    }

    f->lista = lse_criar();

    if (f->lista == NULL) {
        free(f);
        return NULL;
    }

    return f;
}

/* M08: insere no fim (lse_inserir_fim). 1 = sucesso; 0 = falha ou fila NULL
 * (estado preservado). Nao copia a carga; use cargas nao nulas. */
int fila_enfileirar(t_fila *f, void *c) {
    if (f == NULL) {
        return 0;
    }

    return lse_inserir_fim(f->lista, c);
}

/* M08: remove a frente (lse_remover_inicio) e devolve a carga sem libera-la.
 * NULL se fila vazia ou NULL. */
void *fila_desenfileirar(t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_remover_inicio(f->lista);
}

/* M08: consulta a frente sem remover (lse_primeiro). NULL se vazia ou NULL. */
void *fila_frente(const t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_primeiro(f->lista);
}

/* M08: destroi a fila. Callback opcional libera cargas remanescentes; fila NULL:
 * sem efeito. */
void fila_destruir(t_fila *f, void (*d)(void *)) {
    if (f == NULL) {
        return;
    }

    lse_destruir(f->lista, d);
    free(f);
}
