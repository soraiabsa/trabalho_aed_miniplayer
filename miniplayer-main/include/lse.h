#ifndef LSE_H
#define LSE_H
/* Representacao opaca: t_elem e campos de t_lse ficam em lse.c. */
typedef struct lse t_lse;

/* Compara a carga de um no com uma chave: 0 = iguais, <0 = carga menor, >0 = carga maior. */
typedef int (*t_comparador)(const void *carga, const void *chave);
typedef t_comparador t_comparador_lse; /* nome usado no enunciado da M04 */
typedef t_comparador t_lse_comparador; /* nome usado no enunciado da M05 */
typedef void (*t_lse_destruir_carga)(void *carga);
typedef void (*t_lse_visitar)(void *carga);

t_lse *lse_criar(void);
int lse_tamanho(const t_lse *lista);
void *lse_primeiro(const t_lse *lista);
int lse_inserir_inicio(t_lse *lista, void *carga);
int lse_inserir_fim(t_lse *lista, void *carga);
void *lse_remover_inicio(t_lse *lista);
void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar);
void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar);
int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar);
void lse_percorrer(const t_lse *lista, t_lse_visitar visitar); /* M03 */
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));
#endif
