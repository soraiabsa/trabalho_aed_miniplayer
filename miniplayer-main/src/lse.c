
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao interna: NAO mover para lse.h. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

/* Invariantes (M08):
 *  - vazia: inicio == NULL, fim == NULL, tamanho == 0;
 *  - nao vazia: inicio e fim nao nulos, fim alcancavel a partir de inicio e
 *    fim->prox == NULL; ha exatamente `tamanho` nos;
 *  - um unico no: inicio == fim. */
struct lse {
    t_elem *inicio;
    t_elem *fim; /* M08: ultimo no; permite inserir_fim em O(1) */
    int tamanho;
};

/* M03: aloca um no isolado (prox == NULL). Retorna NULL se faltar memoria.
 * Funcao interna: t_elem nunca aparece fora deste arquivo. */
static t_elem *criar_elem_lse(void *carga) {
    t_elem *novo = malloc(sizeof(t_elem));

    if (novo == NULL) {
        return NULL;
    }

    novo->carga = carga;
    novo->prox = NULL;

    return novo;
}

/* M02: cria uma lista vazia. */
t_lse *lse_criar(void) {
    t_lse *l = malloc(sizeof(t_lse));

    if (l == NULL) {
        return NULL;
    }

    l->inicio = NULL;
    l->fim = NULL;
    l->tamanho = 0;

    return l;
}

/* M02: retorna a quantidade de elementos. */
int lse_tamanho(const t_lse *l) {
    if (l == NULL) {
        return -1;
    }

    return l->tamanho;
}

/* M02: retorna a primeira carga ou NULL se a lista estiver vazia. */
void *lse_primeiro(const t_lse *l) {
    if (l == NULL || l->inicio == NULL) {
        return NULL;
    }

    return l->inicio->carga;
}

/* M03: libera todos os nos e a propria lista. Se destruir_carga != NULL, chama-o
 * uma vez por carga antes de liberar o no; com NULL, as cargas nao sao tocadas
 * (podem estar na pilha, na biblioteca etc.). lista == NULL nao faz nada. */
void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (l == NULL) {
        return;
    }

    t_elem *cam = l->inicio;

    while (cam != NULL) {
        t_elem *prox = cam->prox; /* guarda o proximo antes de liberar o no */

        if (destruir != NULL) {
            destruir(cam->carga);
        }

        free(cam);
        cam = prox;
    }

    free(l);
}

/* M03: insere uma carga no inicio da lista (O(1)). Retorna 1 em sucesso e 0 se
 * lista == NULL ou faltar memoria (lista inalterada). Carga NULL e aceita. */
int lse_inserir_inicio(t_lse *l, void *c) {
    if (l == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);

    if (novo == NULL) {
        return 0;
    }

    novo->prox = l->inicio;
    l->inicio = novo;

    if (l->fim == NULL) {
        l->fim = novo; /* lista estava vazia: o novo no tambem e o ultimo */
    }

    l->tamanho++;

    return 1;
}

/* M03: visita as cargas do inicio ao fim. Nao faz nada se lista ou visitar
 * forem NULL; em lista vazia nao chama o callback. */
void lse_percorrer(const t_lse *l, t_lse_visitar visitar) {
    if (l == NULL || visitar == NULL) {
        return;
    }

    for (t_elem *cam = l->inicio; cam != NULL; cam = cam->prox) {
        visitar(cam->carga);
    }
}

/*Funções ainda nao implementadas */

/* M04/M08: insere no fim da lista. Desde a M08 usa o ponteiro fim e NAO percorre
 * nos: O(1) (na M04 era O(n)). Retorna 1 em sucesso e 0 se lista == NULL ou faltar memoria (lista inalterada). */
int lse_inserir_fim(t_lse *l, void *c) {
    if (l == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);

    if (novo == NULL) {
        return 0;
    }

    if (l->fim == NULL) {
        l->inicio = novo; /* lista vazia */
    } else {
        l->fim->prox = novo;
    }

    l->fim = novo;
    l->tamanho++;

    return 1;
}

/* M04: remove o primeiro no e devolve sua carga (so o no e liberado).
 * Retorna NULL se a lista for NULL ou estiver vazia. */
void *lse_remover_inicio(t_lse *l) {
    if (l == NULL || l->inicio == NULL) {
        return NULL;
    }

    t_elem *removido = l->inicio;
    void *carga = removido->carga;

    l->inicio = removido->prox; /* garante a atualizacao do inicio */

    if (l->inicio == NULL) {
        l->fim = NULL; /* removeu o unico no: lista vazia */
    }

    l->tamanho--;
    free(removido);

    return carga;
}

/* M04: devolve a primeira carga com comparar(carga, chave) == 0, sem alterar a
 * lista. NULL se nao encontrar ou se lista/comparar forem NULL. */
void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return NULL;
    }

    for (t_elem *cam = l->inicio; cam != NULL; cam = cam->prox) {
        if (cmp(cam->carga, ch) == 0) {
            return cam->carga;
        }
    }

    return NULL;
}

/* M04: remove apenas o primeiro no correspondente a chave; libera so o no e
 * devolve a carga. NULL se nao encontrar ou se lista/comparar forem NULL. */
void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return NULL;
    }

    t_elem *anterior = NULL;
    t_elem *cam = l->inicio;

    while (cam != NULL && cmp(cam->carga, ch) != 0) {
        anterior = cam;
        cam = cam->prox;
    }

    if (cam == NULL) {
        return NULL; /* chave inexistente: lista intacta */
    }

    if (anterior == NULL) {
        l->inicio = cam->prox;       /* removendo a cabeca */
    } else {
        anterior->prox = cam->prox;  /* religa o anterior ao seguinte */
    }

    if (cam == l->fim) {
        l->fim = anterior;           /* removeu o ultimo (NULL se era o unico) */
    }

    void *carga = cam->carga;

    l->tamanho--;
    free(cam);

    return carga;
}

/* M05: insere mantendo a lista ordenada segundo comparar(carga_existente, nova) (ordem
 * crescente). Em empates a nova carga entra DEPOIS das iguais (insercao estavel).
 * Pressupoe lista ja ordenada. Retorna 1 em sucesso e 0 se lista/comparar forem
 * NULL ou faltar memoria (lista inalterada). Pior caso O(n). */
int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);

    if (novo == NULL) {
        return 0;
    }

    t_elem *anterior = NULL;
    t_elem *cam = l->inicio;

    /* avanca enquanto o elemento existente for <= a nova carga */
    while (cam != NULL && cmp(cam->carga, c) <= 0) {
        anterior = cam;
        cam = cam->prox;
    }

    novo->prox = cam;

    if (anterior == NULL) {
        l->inicio = novo;
    } else {
        anterior->prox = novo;
    }

    if (cam == NULL) {
        l->fim = novo; /* entrou no final (inclusive em empates) */
    }

    l->tamanho++;

    return 1;
}
