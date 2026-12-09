/* Teste proprio da dupla (M09): fila de reproducao no player com falha de malloc
 * simulada (-Wl,--wrap=malloc, como em test_falha_alocacao.c). Confere que
 * player_enfileirar e player_proximo preservam fila e estado em caso de falha e
 * que player_criar nao vaza nos 7 pontos de alocacao (conferir com ASan). */
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include "player.h"
#include "musica.h"

void *__real_malloc(size_t n);
static int falhar_em = -1; /* -1: nunca; k >= 0: a (k+1)-esima chamada devolve NULL */
void *__wrap_malloc(size_t n) {
    if (falhar_em == 0) { falhar_em = -1; return NULL; }
    if (falhar_em > 0) falhar_em--;
    return __real_malloc(n);
}

int main(void) {
    t_musica *A = musica_criar(1, "A", "X", 1), *B = musica_criar(2, "B", "X", 1);
    t_musica *C = musica_criar(3, "C", "X", 1);
    assert(A && B && C);

    /* player_criar: player + 2 alocacoes por pilha + 2 da fila = 7 */
    for (int k = 0; k < 7; k++) { falhar_em = k; assert(player_criar() == NULL); }
    falhar_em = -1;

    t_player *p = player_criar(); assert(p);

    /* enfileirar: falha de alocacao preserva a fila */
    assert(player_enfileirar(p, B) == 1);
    falhar_em = 0; assert(player_enfileirar(p, C) == 0);
    assert(player_proxima(p) == B);

    /* proximo: a falha ao empilhar a atual no historico preserva fila e estado */
    assert(player_reproduzir(p, A) == 1);
    falhar_em = 0; assert(player_proximo(p) == 0);
    assert(player_atual(p) == A && player_proxima(p) == B && player_anterior(p) == 0);

    /* sem falha: consome exatamente uma entrada */
    assert(player_proximo(p) == 1 && player_atual(p) == B && player_proxima(p) == NULL);
    assert(player_anterior(p) == 1 && player_atual(p) == A);

    /* mesma musica na frente e atual: consome a entrada sem alterar historico/avanco */
    assert(player_avancar(p) == 1 && player_atual(p) == B);
    assert(player_enfileirar(p, B) == 1 && player_proximo(p) == 1);
    assert(player_atual(p) == B && player_proxima(p) == NULL);
    assert(player_anterior(p) == 1 && player_atual(p) == A);

    player_destruir(p);
    musica_destruir(A); musica_destruir(B); musica_destruir(C);
    puts("test_player_fila: OK");
    return 0;
}
