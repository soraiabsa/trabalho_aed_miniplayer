/* Teste proprio da dupla (M10): limites do formato textual, validacao antes de
 * abrir o arquivo, limpeza em erro (conferir com ASan/LeakSanitizer) e ordem. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
#define ARQUIVO "build/test_persistencia.txt"

static void escrever(const char *conteudo) {
    FILE *f = fopen(ARQUIVO, "wb"); assert(f);
    assert(fputs(conteudo, f) >= 0); assert(fclose(f) == 0);
}
static int carrega(const char *conteudo) {
    escrever(conteudo);
    t_lse *l = biblioteca_carregar(ARQUIVO);
    int ok = (l != NULL);
    lse_destruir(l, musica_destruir);
    return ok;
}
static void inserir(t_lse *l, int id, const char *titulo, const char *artista, int duracao) {
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    assert(m && lse_inserir_fim(l, m) == 1);
}

int main(void) {
    char t79[80], t80[81];
    memset(t79, 'x', 79); t79[79] = '\0';
    memset(t80, 'x', 80); t80[80] = '\0';

    /* ida e volta: extremos de int, titulo/artista de 79 bytes, duplicatas, ordem */
    t_lse *l = lse_criar(); assert(l);
    inserir(l, INT_MIN, t79, t79, 0);
    inserir(l, INT_MAX, "Z", "Y", INT_MAX);
    inserir(l, INT_MAX, "Z", "Y", INT_MAX);
    inserir(l, -1, "com espaco", "a-b", 7);
    assert(biblioteca_salvar(l, ARQUIVO) == 1);
    t_lse *r = biblioteca_carregar(ARQUIVO);
    assert(r && lse_tamanho(r) == 4);
    t_musica *m = lse_primeiro(r);
    assert(m->id == INT_MIN && strcmp(m->titulo, t79) == 0 && m->duracao == 0);
    assert(lse_remover_inicio(r) == m); musica_destruir(m);
    m = lse_remover_inicio(r); assert(m->id == INT_MAX && m->duracao == INT_MAX); musica_destruir(m);
    m = lse_remover_inicio(r); assert(m->id == INT_MAX); musica_destruir(m);
    m = lse_remover_inicio(r); assert(m->id == -1 && strcmp(m->titulo, "com espaco") == 0); musica_destruir(m);
    lse_destruir(r, musica_destruir);

    /* salvar nao altera a lista */
    assert(lse_tamanho(l) == 4);
    lse_destruir(l, musica_destruir);

    /* salvar rejeita registros invalidos sem tocar no arquivo existente */
    t_musica invalida = {1, "ok", "ok", 1};
    t_lse *v = lse_criar(); assert(v);
    assert(lse_inserir_fim(v, &invalida) == 1);
    escrever("intacto\n");
    memset(invalida.titulo, 'x', sizeof invalida.titulo);          /* sem NUL */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    strcpy(invalida.titulo, "ok"); strcpy(invalida.artista, "a\rb"); /* CR */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    strcpy(invalida.artista, "a\nb");                               /* LF */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    strcpy(invalida.artista, "");                                   /* vazio */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    strcpy(invalida.artista, "ok"); invalida.duracao = -1;          /* negativa */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    invalida.duracao = 1;
    assert(biblioteca_salvar(v, "") == 0);                          /* caminho vazio */
    assert(biblioteca_salvar(v, "build/inexistente/x.txt") == 0);   /* nao abre */
    lse_destruir(v, NULL);
    v = lse_criar(); assert(v && lse_inserir_fim(v, NULL) == 1);    /* carga NULL */
    assert(biblioteca_salvar(v, ARQUIVO) == 0);
    lse_destruir(v, NULL);
    FILE *f = fopen(ARQUIVO, "r"); char linha[64]; assert(f);
    assert(fgets(linha, sizeof linha, f) && strcmp(linha, "intacto\n") == 0);
    assert(fclose(f) == 0);
    (void)t80;

    /* carregar: validos */
    assert(carrega("") == 1);                       /* zero bytes: vazia */
    assert(carrega("+5;A;B;+3") == 1);              /* sinal explicito, sem quebra final */
    assert(carrega("-2147483648;A;B;2147483647\n") == 1);
    assert(carrega("1;A;B;0\r\n2;C;D;1\r\n") == 1);

    /* carregar: invalidos (cada um deve devolver NULL sem vazar a lista parcial) */
    assert(carrega("\n") == 0);                     /* linha vazia */
    assert(carrega("1;A;B;1\r\r\n") == 0);         /* CR extra */
    assert(carrega("1;A;B;") == 0);                 /* duracao vazia */
    assert(carrega(";A;B;1") == 0);                 /* id vazio */
    assert(carrega("1;A;;1") == 0);                 /* artista vazio */
    assert(carrega(" 1;A;B;1") == 0);               /* espaco no numero */
    assert(carrega("1;A;B;1 ") == 0);
    assert(carrega("1;A;B;+") == 0);                /* sinal sem digitos */
    assert(carrega("2147483648;A;B;1") == 0);       /* fora do intervalo de int */
    assert(carrega("-2147483649;A;B;1") == 0);
    assert(carrega("1;A;B;2147483648") == 0);
    assert(carrega("1;A;B;0x10") == 0);             /* hexadecimal nao e decimal */
    assert(carrega("1;A;B;1\n2;C;D\n") == 0);       /* erro na 2a linha, apos 1a valida */

    /* limites de tamanho: 79 bytes ok, 80 rejeitado */
    char buffer[400];
    snprintf(buffer, sizeof buffer, "1;%s;%s;1\n", t79, t79); assert(carrega(buffer) == 1);
    snprintf(buffer, sizeof buffer, "1;%s;B;1\n", t80); assert(carrega(buffer) == 0);
    snprintf(buffer, sizeof buffer, "1;A;%s;1\n", t80); assert(carrega(buffer) == 0);

    /* argumentos invalidos e arquivo inexistente */
    assert(biblioteca_carregar(NULL) == NULL && biblioteca_carregar("") == NULL);
    assert(remove(ARQUIVO) == 0 && biblioteca_carregar(ARQUIVO) == NULL);

    puts("test_persistencia: OK");
    return 0;
}
