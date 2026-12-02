/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"
#include "musica.h" /* apenas a struct t_musica: a lista nao depende dela */

/* Estado compartilhado pelos callbacks de percurso/destruicao. */
static void *esperadas[8];
static int indice;
static int destruidas;

/* Callback de percurso: confere se a carga visitada e a esperada, na ordem. */
static void verificar_ordem(void *carga) {
    assert(indice < 8);
    assert(carga == esperadas[indice]);
    indice++;
}

/* Callback destrutor para cargas int alocadas no heap. */
static void destruir_int(void *carga) {
    assert(carga != NULL);
    destruidas++;
    free(carga);
}

/* Percorre a lista e confere tamanho, ordem e numero de visitas. */
static void conferir(const t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    indice = 0;
    lse_percorrer(l, verificar_ordem);
    assert(indice == n);
}

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    conferir(l, 0);               /* percurso sem nenhuma visita */
    lse_percorrer(NULL, verificar_ordem); /* NULL: nao faz nada */
    lse_percorrer(l, NULL);               /* callback NULL: nao faz nada */
    assert(indice == 0);
    lse_destruir(l, NULL);
}

static void teste_encadeamento_e_percurso(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar();
    assert(l != NULL);

    /* Um elemento: tamanho 1, primeiro correto, uma visita. */
    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_primeiro(l) == &a);
    esperadas[0] = &a;
    conferir(l, 1);

    /* Tres elementos: ordem inversa a da insercao (LIFO na cabeca). */
    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_primeiro(l) == &b);
    esperadas[0] = &b; esperadas[1] = &a;
    conferir(l, 2);

    assert(lse_inserir_inicio(l, &c) == 1);
    assert(lse_primeiro(l) == &c);
    esperadas[0] = &c; esperadas[1] = &b; esperadas[2] = &a;
    conferir(l, 3);

    /* Destruir com NULL nao toca nas cargas (que estao na pilha). */
    lse_destruir(l, NULL);
    assert(a == 1 && b == 2 && c == 3);
}

static void teste_carga_generica(void) {
    /* Carga int e carga t_musica na mesma API, sem a lista conhecer os tipos. */
    int n = 7;
    t_musica m1 = {1, "Musica 1", "Artista 1", 100};
    t_musica m2 = {2, "Musica 2", "Artista 2", 200};

    t_lse *li = lse_criar();
    assert(li != NULL);
    assert(lse_inserir_inicio(li, &n) == 1);
    esperadas[0] = &n;
    conferir(li, 1);
    lse_destruir(li, NULL);

    t_lse *lm = lse_criar();
    assert(lm != NULL);
    assert(lse_inserir_inicio(lm, &m1) == 1);
    assert(lse_inserir_inicio(lm, &m2) == 1);
    assert(((t_musica *)lse_primeiro(lm))->id == 2);
    esperadas[0] = &m2; esperadas[1] = &m1;
    conferir(lm, 2);
    lse_destruir(lm, NULL);
    assert(m1.id == 1 && m2.id == 2);

    /* Decisao M03: carga NULL e aceita (um no ainda e um no). */
    t_lse *ln = lse_criar();
    assert(ln != NULL);
    assert(lse_inserir_inicio(ln, NULL) == 1);
    assert(lse_tamanho(ln) == 1);
    assert(lse_primeiro(ln) == NULL); /* ambiguo com lista vazia: ver docs */
    lse_destruir(ln, NULL);
}

static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int i = 0; i < 3; i++) {
        int *p = malloc(sizeof *p);
        assert(p != NULL);
        *p = i;
        assert(lse_inserir_inicio(l, p) == 1);
    }
    destruidas = 0;
    lse_destruir(l, destruir_int); /* chama o callback uma vez por carga */
    assert(destruidas == 3);

    /* Lista vazia com callback: nenhuma chamada. */
    l = lse_criar();
    assert(l != NULL);
    destruidas = 0;
    lse_destruir(l, destruir_int);
    assert(destruidas == 0);
}

int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    lse_destruir(NULL, NULL); /* destruir NULL nao pode quebrar */
    puts("M03: todos os testes passaram.");
    return 0;
}
