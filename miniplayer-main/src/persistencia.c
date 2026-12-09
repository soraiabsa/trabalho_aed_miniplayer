#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_BUFFER_LINHA 256
#define TAMANHO_MAXIMO_TEXTO 79 /* titulo e artista cabem em 80 bytes com o NUL */
#define QUANTIDADE_CAMPOS 4

/* Contexto privado temporario do salvamento: o callback de lse_percorrer recebe
 * so a carga. E reinicializado a cada chamada de biblioteca_salvar. Solucao
 * sequencial: nao reentrante e nao thread-safe. */
static struct {
    FILE *arquivo;
    int erro;
} contexto_salvar;

/* Texto valido: 1 a 79 bytes antes do NUL (que precisa existir no vetor de 80),
 * sem ';', CR ou LF. */
static int texto_valido(const char *texto, size_t capacidade) {
    const char *fim = memchr(texto, '\0', capacidade);

    if (fim == NULL) {
        return 0; /* sem terminador: nao e string */
    }

    size_t tamanho = (size_t)(fim - texto);

    if (tamanho < 1 || tamanho > TAMANHO_MAXIMO_TEXTO) {
        return 0;
    }

    return strpbrk(texto, ";\r\n") == NULL;
}

static int musica_valida(const t_musica *musica) {
    if (musica == NULL) {
        return 0;
    }

    return texto_valido(musica->titulo, sizeof musica->titulo) &&
           texto_valido(musica->artista, sizeof musica->artista) &&
           musica->duracao >= 0;
}

/* Percurso de validacao: so marca erro, nao escreve. */
static void validar_musica(void *carga) {
    if (!musica_valida(carga)) {
        contexto_salvar.erro = 1;
    }
}

static void gravar_musica(void *carga) {
    const t_musica *musica = carga;

    if (contexto_salvar.erro) {
        return;
    }

    if (fprintf(contexto_salvar.arquivo, "%d;%s;%s;%d\n", musica->id,
                musica->titulo, musica->artista, musica->duracao) < 0) {
        contexto_salvar.erro = 1;
    }
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') {
        return 0;
    }

    contexto_salvar.arquivo = NULL;
    contexto_salvar.erro = 0;
    lse_percorrer(biblioteca, validar_musica);

    if (contexto_salvar.erro) {
        return 0; /* nada foi aberto: arquivo existente fica intacto */
    }

    contexto_salvar.arquivo = fopen(caminho, "w");

    if (contexto_salvar.arquivo == NULL) {
        return 0;
    }

    lse_percorrer(biblioteca, gravar_musica);

    int fechou = fclose(contexto_salvar.arquivo);
    int sucesso = !contexto_salvar.erro && fechou == 0;

    contexto_salvar.arquivo = NULL;

    return sucesso;
}

/* Resultados de ler_linha. */
#define LINHA_LIDA 1
#define LINHA_FIM_ARQUIVO 0
#define LINHA_INVALIDA -1

/* Le uma linha por caracteres (fgetc), sem o LF e sem o CR de um CRLF. Rejeita
 * linha com mais de TAMANHO_BUFFER_LINHA - 1 bytes, NUL embutido e erro de
 * leitura. Ultima linha sem quebra e aceita; EOF sem nenhum byte e fim. */
static int ler_linha(FILE *arquivo, char *linha) {
    size_t tamanho = 0;
    int caractere;

    while ((caractere = fgetc(arquivo)) != EOF && caractere != '\n') {
        if (caractere == '\0' || tamanho >= TAMANHO_BUFFER_LINHA - 1) {
            return LINHA_INVALIDA;
        }

        linha[tamanho++] = (char)caractere;
    }

    if (caractere == EOF) {
        if (ferror(arquivo)) {
            return LINHA_INVALIDA;
        }

        if (tamanho == 0) {
            return LINHA_FIM_ARQUIVO;
        }
    } else if (tamanho > 0 && linha[tamanho - 1] == '\r') {
        tamanho--; /* CRLF: so o CR imediatamente antes do LF */
    }

    linha[tamanho] = '\0';

    return LINHA_LIDA;
}

/* Inteiro decimal: sinal opcional e digitos, sem espacos, consumo integral e
 * dentro do intervalo de int. */
static int converter_inteiro(const char *campo, int *valor) {
    char *fim;
    long convertido;

    if (!(campo[0] == '+' || campo[0] == '-' ||
          (campo[0] >= '0' && campo[0] <= '9'))) {
        return 0; /* vazio, espaco ou letra (strtol aceitaria espacos) */
    }

    errno = 0;
    convertido = strtol(campo, &fim, 10);

    if (errno == ERANGE || fim == campo || *fim != '\0' ||
        convertido < INT_MIN || convertido > INT_MAX) {
        return 0;
    }

    *valor = (int)convertido;

    return 1;
}

/* Separa a linha (alterada in loco) em exatamente QUANTIDADE_CAMPOS campos,
 * preservando campos vazios, e valida cada um. 1 = valido. */
static int interpretar_linha(char *linha, int *id, char **titulo,
                             char **artista, int *duracao) {
    char *campos[QUANTIDADE_CAMPOS];
    char *inicio = linha;

    for (int i = 0; i < QUANTIDADE_CAMPOS - 1; i++) {
        char *separador = strchr(inicio, ';');

        if (separador == NULL) {
            return 0; /* campos ausentes */
        }

        *separador = '\0';
        campos[i] = inicio;
        inicio = separador + 1;
    }

    if (strchr(inicio, ';') != NULL) {
        return 0; /* campos extras */
    }

    campos[QUANTIDADE_CAMPOS - 1] = inicio;

    *titulo = campos[1];
    *artista = campos[2];

    return converter_inteiro(campos[0], id) &&
           converter_inteiro(campos[3], duracao) && *duracao >= 0 &&
           texto_valido(*titulo, strlen(*titulo) + 1) &&
           texto_valido(*artista, strlen(*artista) + 1);
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }

    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        return NULL;
    }

    t_lse *biblioteca = lse_criar();
    char linha[TAMANHO_BUFFER_LINHA];
    int resultado;
    int erro = (biblioteca == NULL);

    while (!erro && (resultado = ler_linha(arquivo, linha)) == LINHA_LIDA) {
        int id, duracao;
        char *titulo, *artista;

        if (!interpretar_linha(linha, &id, &titulo, &artista, &duracao)) {
            erro = 1;
            break;
        }

        t_musica *musica = musica_criar(id, titulo, artista, duracao);

        if (musica == NULL) {
            erro = 1;
        } else if (!lse_inserir_fim(biblioteca, musica)) {
            musica_destruir(musica); /* ainda nao pertence a lista */
            erro = 1;
        }
    }

    if (!erro && resultado == LINHA_INVALIDA) {
        erro = 1;
    }

    if (ferror(arquivo)) {
        erro = 1;
    }

    if (fclose(arquivo) != 0) {
        erro = 1;
    }

    if (erro) {
        lse_destruir(biblioteca, musica_destruir); /* aceita NULL */
        return NULL;
    }

    return biblioteca;
}
