/* Teste proprio da dupla (M06): intercalacao de operacoes da pilha. */
#include <assert.h>
#include <stdio.h>
#include "pilha.h"

int main(void) {
    int a = 1, b = 2, c = 3, d = 4;
    t_pilha *p = pilha_criar();
    assert(p != NULL);

    /* Cenario do enunciado: empilha A, B, C; topo; desempilha; empilha D. */
    assert(pilha_empilhar(p, &a) == 1);
    assert(pilha_empilhar(p, &b) == 1);
    assert(pilha_empilhar(p, &c) == 1);
    assert(pilha_topo(p) == &c);
    assert(pilha_desempilhar(p) == &c);
    assert(pilha_empilhar(p, &d) == 1);

    /* Ordem de saida restante: D, B, A. */
    assert(pilha_topo(p) == &d);
    assert(pilha_desempilhar(p) == &d);
    assert(pilha_desempilhar(p) == &b);

    /* Esvaziar no meio e voltar a usar. */
    assert(pilha_empilhar(p, &c) == 1);
    assert(pilha_desempilhar(p) == &c);
    assert(pilha_desempilhar(p) == &a);
    assert(pilha_desempilhar(p) == NULL);
    assert(pilha_topo(p) == NULL);
    assert(pilha_empilhar(p, &b) == 1);
    assert(pilha_topo(p) == &b);

    /* Muitos elementos: LIFO estrito. */
    int v[100];
    t_pilha *q = pilha_criar();
    assert(q != NULL);
    for (int i = 0; i < 100; i++) { v[i] = i; assert(pilha_empilhar(q, &v[i]) == 1); }
    for (int i = 99; i >= 0; i--) { assert(pilha_desempilhar(q) == &v[i]); }
    assert(pilha_desempilhar(q) == NULL);

    pilha_destruir(q, NULL);
    pilha_destruir(p, NULL);
    puts("test_pilha_intercalacao: OK");
    return 0;
}
