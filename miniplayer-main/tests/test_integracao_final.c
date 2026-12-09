/* Teste proprio da dupla (M11): caso limite de integracao pelas APIs.
 * Biblioteca com IDs repetidos e fila com a mesma musica varias vezes sobrevivem
 * ao ciclo salvar -> destruir player e biblioteca -> carregar; biblioteca vazia
 * e player vazio; arquivo invalido nao afeta a sessao em uso. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
#define ARQUIVO "build/test_integracao_final.txt"

static int buscar_id(const void *carga, const void *chave) {
    return ((const t_musica *)carga)->id - *(const int *)chave;
}

int main(void) {
    /* biblioteca vazia: ciclo completo e player vazio */
    t_lse *l = lse_criar(); t_player *p = player_criar(); assert(l && p);
    assert(biblioteca_salvar(l, ARQUIVO) == 1);
    player_destruir(p); lse_destruir(l, musica_destruir);
    l = biblioteca_carregar(ARQUIVO); assert(l && lse_tamanho(l) == 0);
    p = player_criar(); assert(p);
    assert(!player_atual(p) && !player_proxima(p) && !player_proximo(p));
    assert(!player_anterior(p) && !player_avancar(p));
    player_destruir(p); lse_destruir(l, musica_destruir);

    /* IDs repetidos: a busca devolve a primeira; a ordem e as duplicatas persistem */
    l = lse_criar(); assert(l);
    const char *titulos[] = {"Primeira", "Segunda", "Terceira"};
    for (int i = 0; i < 3; i++) {
        t_musica *m = musica_criar(7, titulos[i], "Mesmo ID", 10 * (i + 1));
        assert(m && lse_inserir_fim(l, m) == 1);
    }
    int id = 7;
    t_musica *primeira = lse_buscar(l, &id, buscar_id);
    assert(primeira && strcmp(primeira->titulo, "Primeira") == 0);

    /* fila com a mesma musica 3 vezes: consome uma entrada por chamada */
    p = player_criar(); assert(p);
    for (int i = 0; i < 3; i++) assert(player_enfileirar(p, primeira) == 1);
    assert(player_proximo(p) == 1 && player_atual(p) == primeira);
    assert(player_proxima(p) == primeira);
    assert(player_proximo(p) == 1 && player_proximo(p) == 1);
    assert(player_proximo(p) == 0 && player_anterior(p) == 0 && player_avancar(p) == 0);

    assert(biblioteca_salvar(l, ARQUIVO) == 1);
    player_destruir(p);                         /* player antes da biblioteca */
    lse_destruir(l, musica_destruir);

    l = biblioteca_carregar(ARQUIVO); assert(l && lse_tamanho(l) == 3);
    primeira = lse_buscar(l, &id, buscar_id);
    assert(primeira && strcmp(primeira->titulo, "Primeira") == 0 && primeira->duracao == 10);
    assert(lse_remover_inicio(l) == primeira);
    t_musica *segunda = lse_primeiro(l);
    assert(segunda && strcmp(segunda->titulo, "Segunda") == 0);
    assert(lse_inserir_inicio(l, primeira) == 1);   /* devolve a primeira ao inicio */

    /* arquivo invalido: carregar falha e a sessao em uso continua utilizavel */
    p = player_criar(); assert(p);
    assert(player_reproduzir(p, primeira) && player_enfileirar(p, segunda));
    FILE *f = fopen(ARQUIVO, "w"); assert(f);
    assert(fputs("1;A;B;1\nlixo\n", f) >= 0 && fclose(f) == 0);
    assert(biblioteca_carregar(ARQUIVO) == NULL);
    assert(lse_tamanho(l) == 3 && player_atual(p) == primeira && player_proxima(p) == segunda);
    assert(player_proximo(p) == 1 && player_atual(p) == segunda);

    player_destruir(p); lse_destruir(l, musica_destruir);
    assert(remove(ARQUIVO) == 0);
    puts("test_integracao_final: OK");
    return 0;
}
