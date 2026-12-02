/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}

/* Percurso com conferencia de ordem: tamanho e sequencia de cargas esperadas. */
static void *esperados[8];
static int visitas;
static void verificar(void *carga) {
    assert(visitas < 8);
    assert(carga == esperados[visitas]);
    visitas++;
}
static void conferir(const t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n);
}

static void teste_vazia_inicio_meio_fim(void) {
    int v10 = 10, v20 = 20, v30 = 30, v40 = 40, v5 = 5;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &v20, comparar_int) == 1);   /* lista vazia */
    esperados[0] = &v20; conferir(l, 1);
    assert(lse_inserir_ordenado(l, &v10, comparar_int) == 1);   /* antes do primeiro */
    esperados[0] = &v10; esperados[1] = &v20; conferir(l, 2);
    assert(lse_inserir_ordenado(l, &v40, comparar_int) == 1);   /* depois do ultimo */
    esperados[0] = &v10; esperados[1] = &v20; esperados[2] = &v40; conferir(l, 3);
    assert(lse_inserir_ordenado(l, &v30, comparar_int) == 1);   /* no meio */
    esperados[0] = &v10; esperados[1] = &v20; esperados[2] = &v30; esperados[3] = &v40;
    conferir(l, 4);
    assert(lse_inserir_ordenado(l, &v5, comparar_int) == 1);    /* novo menor de todos */
    esperados[0] = &v5; esperados[1] = &v10; esperados[2] = &v20;
    esperados[3] = &v30; esperados[4] = &v40;
    conferir(l, 5);
    assert(lse_primeiro(l) == &v5);
    lse_destruir(l,NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);

    /* Empates: a nova carga entra DEPOIS das iguais (ordem de chegada). */
    assert(lse_inserir_ordenado(l,&a,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&b,comparar_musica)==1);
    esperados[0]=&a; esperados[1]=&b; conferir(l,2);
    assert(lse_inserir_ordenado(l,&c,comparar_musica)==1);   /* menor: vai para o inicio */
    esperados[0]=&c; esperados[1]=&a; esperados[2]=&b; conferir(l,3);
    assert(lse_inserir_ordenado(l,&d,comparar_musica)==1);   /* igual as duas: vai para o fim */
    esperados[0]=&c; esperados[1]=&a; esperados[2]=&b; esperados[3]=&d; conferir(l,4);

    /* A busca (primeira ocorrencia) devolve a mais antiga entre as iguais. */
    musica_t ref={10,""};
    assert(lse_buscar(l,&ref,comparar_musica)==&a);

    lse_destruir(l,NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int x=1, y=2, z=3;
    t_lse *l=lse_criar(); assert(l);

    /* Argumentos invalidos: retorno 0 e lista inalterada. */
    assert(lse_inserir_ordenado(NULL,&x,comparar_int)==0);
    assert(lse_inserir_ordenado(l,&x,NULL)==0);
    conferir(l,0);
    assert(lse_inserir_ordenado(l,&y,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&z,NULL)==0);
    esperados[0]=&y; conferir(l,1);

    /* Remocao seguida de reinsercao continua ordenada, inclusive no final. */
    assert(lse_remover(l,&y,comparar_int)==&y);
    conferir(l,0);
    assert(lse_inserir_ordenado(l,&z,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&x,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&y,comparar_int)==1);
    esperados[0]=&x; esperados[1]=&y; esperados[2]=&z; conferir(l,3);
    assert(lse_remover_inicio(l)==&x);
    assert(lse_inserir_ordenado(l,&x,comparar_int)==1);
    esperados[0]=&x; esperados[1]=&y; esperados[2]=&z; conferir(l,3);

    lse_destruir(l,NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
