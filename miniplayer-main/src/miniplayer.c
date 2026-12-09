#include "miniplayer.h"
#include <stdio.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("M01: implemente musica_criar e musica_destruir.");
}

/* ---------------------------------------------------------------------------
 * M11 — aplicacao integrada (biblioteca + player + persistencia).
 * A biblioteca (t_lse de t_musica) POSSUI as musicas; o player so as referencia.
 * O player e sempre destruido antes da biblioteca. Nao ha exclusao de musicas.
 * --------------------------------------------------------------------------- */

#define ARQUIVO_PADRAO "data/biblioteca.txt"
#define TAMANHO_ENTRADA 256
#define TAMANHO_MAXIMO_TEXTO 79 /* mesmo limite do formato M10 */

/* Resultados de ler_entrada. */
#define ENTRADA_LIDA 1
#define ENTRADA_FIM 0
#define ENTRADA_LONGA -1

/* Le uma linha da entrada padrao sem o LF/CR final. Linhas maiores que o buffer
 * sao descartadas ate o LF e devolvem ENTRADA_LONGA. EOF devolve ENTRADA_FIM. */
static int ler_entrada(char *entrada) {
    if (fgets(entrada, TAMANHO_ENTRADA, stdin) == NULL) {
        return ENTRADA_FIM;
    }

    size_t tamanho = strcspn(entrada, "\r\n");

    if (entrada[tamanho] == '\0') {
        int caractere;
        int terminou_em_quebra = 0;

        while ((caractere = getchar()) != EOF) {
            if (caractere == '\n') {
                terminou_em_quebra = 1;
                break;
            }
        }

        if (terminou_em_quebra || tamanho == TAMANHO_ENTRADA - 1) {
            entrada[0] = '\0';
            return ENTRADA_LONGA;
        }
    }

    entrada[tamanho] = '\0';

    return ENTRADA_LIDA;
}

/* Mostra o rotulo e le uma linha. 1 = lida; 0 = EOF ou entrada longa demais
 * (mensagem ja exibida); *fim_de_entrada indica EOF. */
static int pedir_entrada(const char *rotulo, char *entrada, int *fim_de_entrada) {
    printf("%s", rotulo);
    fflush(stdout);

    int resultado = ler_entrada(entrada);

    if (resultado == ENTRADA_FIM) {
        *fim_de_entrada = 1;
        return 0;
    }

    if (resultado == ENTRADA_LONGA) {
        puts("Entrada longa demais.");
        return 0;
    }

    return 1;
}

static int converter_inteiro(const char *texto, int *valor) {
    char *fim;
    long convertido;

    if (!(texto[0] == '+' || texto[0] == '-' ||
          (texto[0] >= '0' && texto[0] <= '9'))) {
        return 0;
    }

    errno = 0;
    convertido = strtol(texto, &fim, 10);

    if (errno == ERANGE || fim == texto || *fim != '\0' ||
        convertido < INT_MIN || convertido > INT_MAX) {
        return 0;
    }

    *valor = (int)convertido;

    return 1;
}

/* Titulo/artista: 1 a 79 bytes, sem ';' (o salvamento M10 rejeitaria). */
static int texto_cadastro_valido(const char *texto) {
    size_t tamanho = strlen(texto);

    return tamanho >= 1 && tamanho <= TAMANHO_MAXIMO_TEXTO &&
           strchr(texto, ';') == NULL;
}

/* Compara a carga (t_musica) com uma chave (int *) pelo id. */
static int comparar_id(const void *carga, const void *chave) {
    int id_musica = ((const t_musica *)carga)->id;
    int id_chave = *(const int *)chave;

    return (id_musica > id_chave) - (id_musica < id_chave);
}

/* Localiza pela chave id. Com IDs repetidos (possivel em arquivos carregados),
 * devolve a PRIMEIRA ocorrencia; a listagem mostra a posicao de cada musica. */
static t_musica *localizar_por_id(const t_lse *biblioteca, int id) {
    return lse_buscar(biblioteca, &id, comparar_id);
}

static int posicao_listagem; /* contexto temporario do percurso de listagem */

static void imprimir_linha_musica(void *carga) {
    const t_musica *musica = carga;

    printf("%3d) [id %d] %s - %s (%d s)\n", ++posicao_listagem, musica->id,
           musica->titulo, musica->artista, musica->duracao);
}

static void listar_musicas(const t_lse *biblioteca) {
    if (lse_tamanho(biblioteca) == 0) {
        puts("Biblioteca vazia.");
        return;
    }

    posicao_listagem = 0;
    lse_percorrer(biblioteca, imprimir_linha_musica);
}

static void cadastrar_musica(t_lse *biblioteca, int *fim_de_entrada) {
    char entrada[TAMANHO_ENTRADA];
    char titulo[TAMANHO_ENTRADA];
    char artista[TAMANHO_ENTRADA];
    int id, duracao;

    if (!pedir_entrada("ID: ", entrada, fim_de_entrada)) {
        return;
    }

    if (!converter_inteiro(entrada, &id)) {
        puts("ID invalido.");
        return;
    }

    if (localizar_por_id(biblioteca, id) != NULL) {
        puts("Ja existe musica com esse ID; cadastro cancelado.");
        return;
    }

    if (!pedir_entrada("Titulo: ", titulo, fim_de_entrada)) {
        return;
    }

    if (!texto_cadastro_valido(titulo)) {
        puts("Titulo invalido (1 a 79 caracteres, sem ';').");
        return;
    }

    if (!pedir_entrada("Artista: ", artista, fim_de_entrada)) {
        return;
    }

    if (!texto_cadastro_valido(artista)) {
        puts("Artista invalido (1 a 79 caracteres, sem ';').");
        return;
    }

    if (!pedir_entrada("Duracao (segundos): ", entrada, fim_de_entrada)) {
        return;
    }

    if (!converter_inteiro(entrada, &duracao) || duracao < 0) {
        puts("Duracao invalida.");
        return;
    }

    t_musica *musica = musica_criar(id, titulo, artista, duracao);

    if (musica == NULL) {
        puts("Erro: nao foi possivel criar a musica.");
        return;
    }

    if (!lse_inserir_fim(biblioteca, musica)) {
        musica_destruir(musica); /* ainda nao pertence a biblioteca */
        puts("Erro: nao foi possivel inserir na biblioteca.");
        return;
    }

    puts("Musica cadastrada.");
}

/* Pede um ID e localiza a musica. NULL (com mensagem) se invalido, inexistente
 * ou fim de entrada. */
static t_musica *pedir_musica(const t_lse *biblioteca, int *fim_de_entrada) {
    char entrada[TAMANHO_ENTRADA];
    int id;

    if (!pedir_entrada("ID da musica: ", entrada, fim_de_entrada)) {
        return NULL;
    }

    if (!converter_inteiro(entrada, &id)) {
        puts("ID invalido.");
        return NULL;
    }

    t_musica *musica = localizar_por_id(biblioteca, id);

    if (musica == NULL) {
        puts("Musica nao encontrada.");
    }

    return musica;
}

static void mostrar_musica_ou_vazio(const char *rotulo, t_musica *musica,
                                    const char *mensagem_vazia) {
    if (musica == NULL) {
        puts(mensagem_vazia);
        return;
    }

    printf("%s\n", rotulo);
    musica_imprimir(musica);
}

/* Escolhe o caminho: linha vazia usa ARQUIVO_PADRAO. 0 se nao houver caminho. */
static int pedir_caminho(char *caminho, int *fim_de_entrada) {
    char entrada[TAMANHO_ENTRADA];

    if (!pedir_entrada("Arquivo (Enter = " ARQUIVO_PADRAO "): ", entrada,
                       fim_de_entrada)) {
        return 0;
    }

    strcpy(caminho, entrada[0] == '\0' ? ARQUIVO_PADRAO : entrada);

    return 1;
}

/* Carrega nova biblioteca e novo player ANTES de substituir os antigos. Em
 * qualquer falha, a sessao (biblioteca e player) permanece intacta. */
static int substituir_sessao(t_lse **biblioteca, t_player **player,
                             const char *caminho) {
    t_lse *nova_biblioteca = biblioteca_carregar(caminho);

    if (nova_biblioteca == NULL) {
        return 0;
    }

    t_player *novo_player = player_criar();

    if (novo_player == NULL) {
        lse_destruir(nova_biblioteca, musica_destruir);
        return 0;
    }

    player_destruir(*player); /* antes de liberar as musicas que ele referencia */
    lse_destruir(*biblioteca, musica_destruir);
    *player = novo_player;
    *biblioteca = nova_biblioteca;

    return 1;
}

static void exibir_menu(void) {
    puts("\n=== MiniPlayer ===");
    puts(" 1) Cadastrar musica");
    puts(" 2) Listar musicas");
    puts(" 3) Localizar musica por ID");
    puts(" 4) Selecionar (reproduzir) musica por ID");
    puts(" 5) Consultar musica atual");
    puts(" 6) Enfileirar musica por ID");
    puts(" 7) Consultar proxima da fila");
    puts(" 8) Reproduzir proxima da fila");
    puts(" 9) Anterior");
    puts("10) Avancar");
    puts("11) Salvar biblioteca");
    puts("12) Carregar biblioteca");
    puts(" 0) Sair (salva a biblioteca)");
}

/* Salva ao sair. Em erro, pergunta se deve sair mesmo assim (EOF = sair). */
static int salvar_ao_sair(const t_lse *biblioteca, int *fim_de_entrada) {
    char entrada[TAMANHO_ENTRADA];

    while (!biblioteca_salvar(biblioteca, ARQUIVO_PADRAO)) {
        puts("Erro ao salvar a biblioteca em " ARQUIVO_PADRAO ".");

        if (!pedir_entrada("Sair mesmo assim? (s/n): ", entrada,
                           fim_de_entrada)) {
            if (*fim_de_entrada) {
                return 0;
            }

            continue;
        }

        if (entrada[0] == 's' || entrada[0] == 'S') {
            return 0;
        }
    }

    puts("Biblioteca salva em " ARQUIVO_PADRAO ".");

    return 1;
}

int miniplayer_executar(void) {
    t_lse *biblioteca = NULL;
    t_player *player = player_criar();
    int pode_salvar_ao_sair = 1;
    int fim_de_entrada = 0;
    int continuar = 1;
    char entrada[TAMANHO_ENTRADA];

    if (player == NULL) {
        puts("Erro: nao foi possivel iniciar o player.");
        return 1;
    }

    biblioteca = biblioteca_carregar(ARQUIVO_PADRAO);

    if (biblioteca != NULL) {
        printf("Biblioteca carregada de " ARQUIVO_PADRAO " (%d musicas).\n",
               lse_tamanho(biblioteca));
    } else {
        FILE *existente = fopen(ARQUIVO_PADRAO, "r");

        biblioteca = lse_criar();

        if (biblioteca == NULL) {
            player_destruir(player);
            puts("Erro: nao foi possivel iniciar a biblioteca.");
            return 1;
        }

        if (existente != NULL) {
            fclose(existente);
            pode_salvar_ao_sair = 0; /* nao sobrescrever arquivo existente invalido */
            puts("Aviso: " ARQUIVO_PADRAO " existe mas nao pode ser carregado.");
            puts("Biblioteca vazia; o salvamento automatico ao sair foi desativado.");
        } else {
            puts("Biblioteca nova (arquivo " ARQUIVO_PADRAO " inexistente).");
        }
    }

    while (continuar) {
        int opcao;

        exibir_menu();

        if (!pedir_entrada("Opcao: ", entrada, &fim_de_entrada)) {
            if (fim_de_entrada) {
                break; /* EOF: encerra como "Sair" */
            }

            continue;
        }

        if (!converter_inteiro(entrada, &opcao)) {
            puts("Opcao invalida.");
            continue;
        }

        switch (opcao) {
        case 1:
            cadastrar_musica(biblioteca, &fim_de_entrada);
            break;
        case 2:
            listar_musicas(biblioteca);
            break;
        case 3: {
            t_musica *musica = pedir_musica(biblioteca, &fim_de_entrada);

            if (musica != NULL) {
                musica_imprimir(musica);
            }

            break;
        }
        case 4: {
            t_musica *musica = pedir_musica(biblioteca, &fim_de_entrada);

            if (musica != NULL) {
                if (player_reproduzir(player, musica)) {
                    printf("Reproduzindo: %s\n", musica->titulo);
                } else {
                    puts("Erro: nao foi possivel reproduzir.");
                }
            }

            break;
        }
        case 5:
            mostrar_musica_ou_vazio("Musica atual:", player_atual(player),
                                    "Nenhuma musica em reproducao.");
            break;
        case 6: {
            t_musica *musica = pedir_musica(biblioteca, &fim_de_entrada);

            if (musica != NULL) {
                if (player_enfileirar(player, musica)) {
                    printf("Enfileirada: %s\n", musica->titulo);
                } else {
                    puts("Erro: nao foi possivel enfileirar.");
                }
            }

            break;
        }
        case 7:
            mostrar_musica_ou_vazio("Proxima da fila:", player_proxima(player),
                                    "Fila vazia.");
            break;
        case 8:
            if (player_proximo(player)) {
                printf("Reproduzindo: %s\n", player_atual(player)->titulo);
            } else {
                puts("Nao ha proxima musica na fila.");
            }

            break;
        case 9:
            if (player_anterior(player)) {
                printf("Reproduzindo: %s\n", player_atual(player)->titulo);
            } else {
                puts("Historico vazio.");
            }

            break;
        case 10:
            if (player_avancar(player)) {
                printf("Reproduzindo: %s\n", player_atual(player)->titulo);
            } else {
                puts("Nao ha musica para avancar.");
            }

            break;
        case 11: {
            char caminho[TAMANHO_ENTRADA];

            if (pedir_caminho(caminho, &fim_de_entrada)) {
                if (biblioteca_salvar(biblioteca, caminho)) {
                    printf("Biblioteca salva em %s.\n", caminho);
                    if (strcmp(caminho, ARQUIVO_PADRAO) == 0) {
                        pode_salvar_ao_sair = 1;
                    }
                } else {
                    puts("Erro ao salvar a biblioteca.");
                }
            }

            break;
        }
        case 12: {
            char caminho[TAMANHO_ENTRADA];

            if (pedir_caminho(caminho, &fim_de_entrada)) {
                if (substituir_sessao(&biblioteca, &player, caminho)) {
                    printf("Biblioteca carregada (%d musicas); player reiniciado.\n",
                           lse_tamanho(biblioteca));
                    pode_salvar_ao_sair = 1;
                } else {
                    puts("Erro ao carregar: sessao preservada.");
                }
            }

            break;
        }
        case 0:
            continuar = 0;
            break;
        default:
            puts("Opcao invalida.");
        }
    }

    if (pode_salvar_ao_sair) {
        salvar_ao_sair(biblioteca, &fim_de_entrada);
    } else {
        puts("Biblioteca nao salva automaticamente (use a opcao 11 para salvar).");
    }

    player_destruir(player); /* sempre antes da biblioteca */
    lse_destruir(biblioteca, musica_destruir);

    return 0;
}
