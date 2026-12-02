#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao privada: a pilha COMPOE uma lista (nao copia encadeamento).
 * O topo da pilha e o inicio da lista. */
struct pilha { t_lse *lista; };

/* M06: cria pilha vazia. NULL em falha; libera alocacao parcial. */
t_pilha *pilha_criar(void) {
    t_pilha *p = malloc(sizeof(t_pilha));

    if (p == NULL) {
        return NULL;
    }

    p->lista = lse_criar();

    if (p->lista == NULL) {
        free(p); /* falha parcial: nada vaza */
        return NULL;
    }

    return p;
}

/* M06: empilha (lse_inserir_inicio, O(1)). 1 = sucesso; 0 = falha ou pilha NULL
 * (pilha inalterada). Nao copia a carga; use cargas nao nulas. */
int pilha_empilhar(t_pilha *p, void *c) {
    if (p == NULL) {
        return 0;
    }

    return lse_inserir_inicio(p->lista, c);
}

/* M06: remove o topo e devolve a carga sem libera-la (lse_remover_inicio, O(1)).
 * NULL se a pilha for NULL ou estiver vazia. */
void *pilha_desempilhar(t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }

    return lse_remover_inicio(p->lista);
}

/* M06: consulta o topo sem remover (lse_primeiro, O(1)). NULL se NULL ou vazia. */
void *pilha_topo(const t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }

    return lse_primeiro(p->lista);
}

/* M06: destroi a pilha (O(n)). Callback opcional libera as cargas remanescentes;
 * com NULL, as cargas (emprestadas) sao preservadas. pilha NULL: sem efeito. */
void pilha_destruir(t_pilha *p, void (*d)(void *)) {
    if (p == NULL) {
        return;
    }

    lse_destruir(p->lista, d);
    free(p);
}
