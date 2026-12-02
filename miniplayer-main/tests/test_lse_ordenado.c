/* Teste proprio da dupla (M05): casos extras de lse_inserir_ordenado com int e t_musica. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"
#include "musica.h"

static int comparar_int(const void *carga, const void *chave) {
    int a = *(const int *)carga, b = *(const int *)chave;
    return (a > b) - (a < b);
}
static int comparar_musica_id(const void *carga, const void *chave) {
    int a = ((const t_musica *)carga)->id;
    int b = ((const t_musica *)chave)->id;
    return (a > b) - (a < b);
}

static void *esperados[8];
static int visitas;
static void verificar(void *carga) {
    assert(visitas < 8);
    assert(carga == esperados[visitas]);
    visitas++;
}
static void conferir(t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n);
}

static void teste_ordem_crescente(void) {
    int v1 = 1, v2 = 2, v3 = 3, v4 = 4;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &v3, comparar_int) == 1);   /* lista vazia */
    esperados[0] = &v3; conferir(l, 1);
    assert(lse_inserir_ordenado(l, &v1, comparar_int) == 1);   /* antes do primeiro */
    esperados[0] = &v1; esperados[1] = &v3; conferir(l, 2);
    assert(lse_inserir_ordenado(l, &v4, comparar_int) == 1);   /* depois do ultimo */
    esperados[0] = &v1; esperados[1] = &v3; esperados[2] = &v4; conferir(l, 3);
    assert(lse_inserir_ordenado(l, &v2, comparar_int) == 1);   /* no meio */
    esperados[0] = &v1; esperados[1] = &v2; esperados[2] = &v3; esperados[3] = &v4;
    conferir(l, 4);
    lse_destruir(l, NULL);
}

static void teste_empates_estavel(void) {
    int a = 5, b = 5, c = 5, menor = 1;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    esperados[0] = &a; esperados[1] = &b; esperados[2] = &c; conferir(l, 3);
    assert(lse_inserir_ordenado(l, &menor, comparar_int) == 1);
    esperados[0] = &menor; esperados[1] = &a; esperados[2] = &b; esperados[3] = &c;
    conferir(l, 4);
    lse_destruir(l, NULL);
}

static void teste_musicas_por_id(void) {
    t_musica m1 = {10, "A", "X", 1}, m2 = {20, "B", "Y", 2}, m3 = {30, "C", "Z", 3};
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &m2, comparar_musica_id) == 1);
    assert(lse_inserir_ordenado(l, &m3, comparar_musica_id) == 1);
    assert(lse_inserir_ordenado(l, &m1, comparar_musica_id) == 1);
    esperados[0] = &m1; esperados[1] = &m2; esperados[2] = &m3; conferir(l, 3);
    assert(lse_remover(l, &m2, comparar_musica_id) == &m2);
    esperados[0] = &m1; esperados[1] = &m3; conferir(l, 2);
    lse_destruir(l, NULL);
}

static void teste_invalidos(void) {
    int x = 1;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(NULL, &x, comparar_int) == 0);
    assert(lse_inserir_ordenado(l, &x, NULL) == 0);
    conferir(l, 0);                  /* falhas nao alteram a lista */
    lse_destruir(l, NULL);
}

int main(void) {
    teste_ordem_crescente();
    teste_empates_estavel();
    teste_musicas_por_id();
    teste_invalidos();
    puts("test_lse_ordenado: OK");
    return 0;
}
