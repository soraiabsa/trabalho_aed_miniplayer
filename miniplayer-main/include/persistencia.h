#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "lse.h"

/* M10: persistencia textual da biblioteca. Uma musica por linha, quatro campos
 * separados por ';' (id;titulo;artista;duracao), na ordem da lista. */

/* Grava a biblioteca em caminho (modo "w"). 1 = todas as escritas e o fechamento
 * tiveram sucesso; 0 = erro (argumento NULL, caminho vazio, carga NULL, registro
 * invalido ou erro de E/S). Todos os registros sao validados ANTES de abrir o
 * arquivo; nao modifica a lista nem as musicas. Nao reentrante. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);

/* Le o arquivo e devolve uma NOVA lista que possui as musicas (destruir com
 * lse_destruir(lista, musica_destruir)). NULL em qualquer erro (caminho NULL ou
 * vazio, arquivo inexistente, formato invalido, falta de memoria), sem vazar a
 * lista parcial. Arquivo de zero bytes devolve lista vazia. */
t_lse *biblioteca_carregar(const char *caminho);
#endif
