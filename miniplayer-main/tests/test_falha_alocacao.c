/* Teste proprio da dupla: simula falha de malloc (o linker redireciona malloc
 * para __wrap_malloc; ver regra no Makefile) e confere que cada TAD devolve
 * erro, nao altera o estado e nao vaza memoria parcial. */
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include "lse.h"
#include "pilha.h"
#include "fila.h"
#include "player.h"
#include "musica.h"

void *__real_malloc(size_t n);
static int falhar_em = -1; /* -1: nunca; k >= 0: a (k+1)-esima chamada devolve NULL */
void *__wrap_malloc(size_t n) {
    if (falhar_em == 0) { falhar_em = -1; return NULL; }
    if (falhar_em > 0) falhar_em--;
    return __real_malloc(n);
}

static int visitas;
static void contar(void *c) { (void)c; visitas++; }
static int contar_elementos(const t_lse *l) { visitas = 0; lse_percorrer(l, contar); return visitas; }

int main(void) {
    int a = 1, b = 2, c = 3;

    /* LSE: falha ao alocar no -> 0 e lista inalterada */
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_fim(l, &a) == 1);
    falhar_em = 0; assert(lse_inserir_inicio(l, &b) == 0);
    falhar_em = 0; assert(lse_inserir_fim(l, &b) == 0);
    assert(lse_tamanho(l) == 1 && contar_elementos(l) == 1 && lse_primeiro(l) == &a);
    assert(lse_inserir_fim(l, &c) == 1);   /* fim continua consistente */
    assert(lse_remover_inicio(l) == &a && lse_remover_inicio(l) == &c);
    lse_destruir(l, NULL);
    falhar_em = 0; assert(lse_criar() == NULL);

    /* Pilha: criar com falha na 1a (struct) e na 2a (lista) alocacao */
    falhar_em = 0; assert(pilha_criar() == NULL);
    falhar_em = 1; assert(pilha_criar() == NULL);
    t_pilha *p = pilha_criar(); assert(p);
    assert(pilha_empilhar(p, &a) == 1);
    falhar_em = 0; assert(pilha_empilhar(p, &b) == 0);
    assert(pilha_topo(p) == &a);           /* estado preservado */
    pilha_destruir(p, NULL);

    /* Fila */
    falhar_em = 0; assert(fila_criar() == NULL);
    falhar_em = 1; assert(fila_criar() == NULL);
    t_fila *f = fila_criar(); assert(f);
    assert(fila_enfileirar(f, &a) == 1);
    falhar_em = 0; assert(fila_enfileirar(f, &b) == 0);
    assert(fila_frente(f) == &a && fila_enfileirar(f, &b) == 1);
    assert(fila_desenfileirar(f) == &a && fila_desenfileirar(f) == &b);
    fila_destruir(f, NULL);

    /* Player: player_criar faz 5 mallocs (player + 2 por pilha); falha em cada uma
     * delas deve devolver NULL liberando o que ja foi alocado (conferido com ASan). */
    for (int k = 0; k < 5; k++) { falhar_em = k; assert(player_criar() == NULL); }

    t_musica *A = musica_criar(1, "A", "X", 1), *B = musica_criar(2, "B", "X", 1);
    t_musica *C = musica_criar(3, "C", "X", 1);
    assert(A && B && C);
    t_player *pl = player_criar(); assert(pl);
    assert(player_reproduzir(pl, A) == 1);
    /* reproduzir: falha ao empilhar a atual -> estado intacto */
    falhar_em = 0; assert(player_reproduzir(pl, B) == 0);
    assert(player_atual(pl) == A && player_anterior(pl) == 0);
    assert(player_reproduzir(pl, B) == 1 && player_reproduzir(pl, C) == 1);
    /* anterior: falha ao empilhar no avanco -> nada muda */
    falhar_em = 0; assert(player_anterior(pl) == 0);
    assert(player_atual(pl) == C);
    assert(player_anterior(pl) == 1 && player_atual(pl) == B);
    /* avancar: falha ao empilhar no historico -> nada muda */
    falhar_em = 0; assert(player_avancar(pl) == 0);
    assert(player_atual(pl) == B);
    assert(player_avancar(pl) == 1 && player_atual(pl) == C);
    assert(player_anterior(pl) == 1 && player_anterior(pl) == 1 && player_atual(pl) == A);
    player_destruir(pl);
    musica_destruir(A); musica_destruir(B); musica_destruir(C);

    /* musica_criar com falha de malloc */
    falhar_em = 0; assert(musica_criar(9, "T", "A", 1) == NULL);

    puts("test_falha_alocacao: OK");
    return 0;
}
