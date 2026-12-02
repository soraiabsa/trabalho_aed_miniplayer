/* Teste proprio da dupla (M07): cenario da tabela do enunciado, mesma musica em
 * posicoes diferentes do historico e propriedade das musicas (heap). */
#include <assert.h>
#include <stdio.h>
#include "player.h"
#include "musica.h"

int main(void) {
    t_musica *A = musica_criar(1, "A", "Art", 10);
    t_musica *B = musica_criar(2, "B", "Art", 20);
    t_musica *C = musica_criar(3, "C", "Art", 30);
    t_musica *D = musica_criar(4, "D", "Art", 40);
    assert(A && B && C && D);

    t_player *p = player_criar();
    assert(p != NULL && player_atual(p) == NULL);

    /* Tabela do enunciado */
    assert(player_reproduzir(p, A) && player_atual(p) == A);
    assert(player_reproduzir(p, B) && player_reproduzir(p, C));
    assert(player_anterior(p) && player_atual(p) == B);      /* hist A     avanco C   */
    assert(player_anterior(p) && player_atual(p) == A);      /* hist -     avanco C,B */
    assert(player_avancar(p) && player_atual(p) == B);       /* hist A     avanco C   */
    assert(player_reproduzir(p, D) && player_atual(p) == D); /* hist A,B   avanco -   */
    assert(player_avancar(p) == 0 && player_atual(p) == D);

    /* Mesma musica em posicoes diferentes do historico: A,B,A,B,A */
    t_player *q = player_criar();
    assert(q != NULL);
    assert(player_reproduzir(q, A) && player_reproduzir(q, B));
    assert(player_reproduzir(q, A) && player_reproduzir(q, B));
    assert(player_reproduzir(q, A));
    assert(player_anterior(q) && player_atual(q) == B);
    assert(player_anterior(q) && player_atual(q) == A);
    assert(player_anterior(q) && player_atual(q) == B);
    assert(player_anterior(q) && player_atual(q) == A);
    assert(player_anterior(q) == 0 && player_atual(q) == A);

    /* Repetir a atual preserva o avanco */
    assert(player_avancar(q) && player_atual(q) == B);
    assert(player_reproduzir(q, B) == 1);
    assert(player_avancar(q) && player_atual(q) == A);

    /* Destruir os players nao libera as musicas: ainda podem ser lidas e liberadas */
    player_destruir(p);
    player_destruir(q);
    assert(A->id == 1 && B->id == 2 && C->id == 3 && D->id == 4);
    musica_destruir(A); musica_destruir(B); musica_destruir(C); musica_destruir(D);

    puts("test_player: OK");
    return 0;
}
