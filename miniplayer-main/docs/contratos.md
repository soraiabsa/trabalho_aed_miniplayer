# Contratos dos TADs

## M01 — Módulo de música

### musica_criar
Assinatura:
t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);

- Pré-condições: titulo e artista não devem ser NULL.
- Pós-condições: aloca uma estrutura t_musica e armazena os dados recebidos.
- Sucesso: retorna ponteiro para a música criada.
- Falha: retorna NULL se os textos forem nulos, ultrapassarem os campos ou ocorrer falha de alocação.
- Memória: utiliza malloc para alocar a estrutura.
- Propriedade: quem recebe a música deve garantir sua liberação com musica_destruir.
- Teste associado: tests/test_musica.c.

### musica_destruir
Assinatura:
void musica_destruir(void *carga);

- Pré-condição: carga deve ser NULL ou apontar para memória compatível com free.
- Pós-condição: libera a memória da música.
- Retorno: nenhum.
- Memória: utiliza free.
- Teste associado: tests/test_musica.c.

## Invariantes da LSE
- tamanho >= 0.
- tamanho == 0 se e somente se inicio == NULL.
- Há exatamente tamanho nós alcançáveis a partir de inicio.
- O último nó aponta para NULL e não há ciclos.

## Contratos gerais
- A carga da LSE é genérica (void *).
- A lista administra os nós, não necessariamente as cargas.
- A remoção libera o nó e devolve a carga.
- Pilha e fila reutilizam as operações da LSE.
- A biblioteca possui as músicas; fila e histórico apenas as referenciam.

## M02 — Lista simplesmente encadeada (LSE)

### lse_criar
- Objetivo: criar uma lista vazia.
- Retorno: ponteiro para a lista criada ou NULL em caso de falha de alocação.
- Memória: utiliza malloc para alocar a estrutura.
- Estado inicial: inicio = NULL e tamanho = 0.

### lse_tamanho
- Objetivo: consultar a quantidade de elementos.
- Retorno: quantidade armazenada em tamanho; retorna -1 se a lista for NULL.

### lse_primeiro
- Objetivo: consultar a carga do primeiro nó.
- Retorno: NULL se a lista for NULL ou estiver vazia; caso contrário, retorna a carga do primeiro nó.

### lse_destruir
- Objetivo nesta missão: liberar uma lista vazia.
- Memória: utiliza free para liberar a estrutura da lista.
- A função não libera cargas de terceiros nesta etapa.

### Invariantes da lista vazia
- inicio == NULL.
- tamanho == 0.
- Não existem nós alocados.

## M03 — LSE: inserção no início, percurso e destruição

### lse_inserir_inicio
`int lse_inserir_inicio(t_lse *lista, void *carga);`
- Pré-condição: `lista != NULL`.
- Pós-condição: novo nó é a cabeça; `tamanho` aumenta em 1; a carga **não é copiada**.
- Retorno: 1 em sucesso; 0 se `lista == NULL` ou `malloc` falhar (lista inalterada).
- Custo: O(1).
- **Decisão sobre carga `NULL`:** é aceita (um nó ainda é um nó). Consequência: `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para primeiro nó com carga `NULL`; quem precisa distinguir deve usar `lse_tamanho`. Por isso as missões seguintes usam apenas cargas não nulas.

### lse_percorrer
`void lse_percorrer(const t_lse *lista, t_lse_visitar visitar);` com `typedef void (*t_lse_visitar)(void *carga);`
- Visita as cargas do início ao fim, uma vez cada. Lista vazia: não chama o callback. `lista == NULL` ou `visitar == NULL`: não faz nada.
- O callback não deve inserir/remover nós da mesma lista durante o percurso.
- Nota: o enunciado escreve `t_visitar` no protótipo, mas declara o tipo como `t_lse_visitar`; adotamos `t_lse_visitar`.

### lse_destruir (revisada; substitui a restrição "só lista vazia" da M02)
- Libera **todos** os nós e a lista. Se `destruir_carga != NULL`, chama-o uma vez por carga antes de liberar o nó; com `NULL` não toca nas cargas (não presume heap). `lista == NULL`: sem efeito.
- Custo: O(n), sem contar o callback.

### Quem libera o quê
O **nó** é alocado por `criar_elem_lse` e liberado pela lista (em `lse_destruir`, `lse_remover_inicio` e `lse_remover`). A **carga** é liberada por quem a criou, ou pelo callback passado a `lse_destruir`.

## M04 — Fim, busca e remoção

- `int lse_inserir_fim(t_lse *l, void *carga)`: 1 em sucesso; 0 se `l == NULL` ou sem memória (lista inalterada). Ordem preservada. Custo na M04: O(n); desde a M08: O(1).
- `void *lse_buscar(const t_lse *l, const void *chave, t_comparador cmp)`: devolve a **primeira** carga com `cmp(carga, chave) == 0`; `NULL` se não achar ou se `l`/`cmp` forem `NULL`. Não modifica a lista. O(n).
- `void *lse_remover(t_lse *l, const void *chave, t_comparador cmp)`: remove **só o primeiro** nó correspondente, libera **apenas o nó** e devolve a carga; `NULL` se não achar ou argumentos inválidos (lista intacta). O(n).
- `void *lse_remover_inicio(t_lse *l)`: remove a cabeça e devolve a carga; `NULL` se `l == NULL` ou vazia. O(1).
- `cmp` não pode alterar cargas nem chave. Para músicas compara-se por `id` em código **fora** de `lse.c`.
- **Ambiguidade de `NULL`:** como `NULL` indica "não achou/vazia", cargas `NULL` não devem ser usadas em busca/remoção. Uma API futura poderia devolver um código de status (`int`) e entregar a carga por parâmetro de saída (`void **saida`), ou usar um nó sentinela/um iterador, eliminando a ambiguidade.
- Alias: o enunciado usa `t_comparador_lse`; em `lse.h` foi acrescentado `typedef t_comparador t_comparador_lse;`.

## M05 — lse_inserir_ordenado
`int lse_inserir_ordenado(t_lse *l, void *carga, t_comparador cmp)`
- Pré-condições: `l != NULL`, `cmp != NULL`, e a lista já ordenada (crescente) pelo **mesmo critério**. Corrigir uma lista desordenada não é responsabilidade da operação; usar critérios diferentes em inserções na mesma lista torna o resultado imprevisível.
- Comparação: `cmp(carga_existente, carga_nova)` com **duas cargas** (diferente da busca por chave da M04): negativo, zero ou positivo se a primeira for menor, igual ou maior que a segunda.
- Posição: antes do primeiro elemento **maior** que a nova carga; em empates, **depois** dos iguais (estável, preserva a ordem de chegada).
- Retorno: 1 em sucesso; 0 se `l`/`cmp` forem `NULL` ou faltar memória (lista inalterada, pois o nó é alocado antes de qualquer ligação).
- Invariantes: `tamanho` aumenta exatamente 1; `inicio` aponta para o primeiro nó; sem nós inacessíveis ou ciclos.
- Memória: aloca só o nó; não copia nem assume propriedade da carga (nada de cópia de `t_musica`).
- Custo: tempo O(n) no pior caso, espaço extra O(1).
- Alias: o enunciado usa `t_lse_comparador`; em `lse.h` foi acrescentado `typedef t_comparador t_lse_comparador;`.

## M06 — Pilha (TAD opaco, composição com a LSE)

| Operação | Delegação | Contrato |
|---|---|---|
| `pilha_criar` | `lse_criar` | Aloca pilha + lista vazia; `NULL` em falha, liberando a alocação parcial. |
| `pilha_empilhar` | `lse_inserir_inicio` | 1 sucesso; 0 falha ou pilha `NULL` (pilha inalterada). O(1). |
| `pilha_desempilhar` | `lse_remover_inicio` | Devolve a carga do topo sem liberá-la; `NULL` se vazia/`NULL`. O(1). |
| `pilha_topo` | `lse_primeiro` | Consulta sem remover; `NULL` se vazia/`NULL`. O(1). |
| `pilha_destruir` | `lse_destruir` | Repassa callback opcional e libera a pilha; `NULL` sem efeito. O(n). |

Propriedade: a pilha não copia cargas. Callback `NULL` ⇒ cargas emprestadas são preservadas. Cargas `NULL` não devem ser empilhadas (ambíguo com pilha vazia).

## M07 — Player (`include/player.h`)

| Função | Contrato |
|---|---|
| `player_criar` | Sem música atual e com duas pilhas vazias; `NULL` em falha, liberando o parcial. |
| `player_reproduzir(p, m)` | 1/0. `p` ou `m` `NULL` → 0. Mesma referência que a atual → 1 sem alteração (preserva avanço). Caso contrário empilha a atual no histórico (se existir), seleciona `m` e esvazia o avanço, em O(k) (k = tamanho do avanço). Se o empilhamento falhar → 0 e estado intacto. A primeira reprodução não empilha `NULL`. |
| `player_anterior` | Histórico vazio ou `p` `NULL` → 0, sem alteração. Senão: atual → avanço; topo do histórico → atual; 1. O(1). |
| `player_avancar` | Simétrica, com avanço como origem e histórico como destino. O(1). |
| `player_atual` | Referência atual ou `NULL` (sem música ou `p` `NULL`). |
| `player_destruir` | Libera as duas pilhas e o controlador; **nunca** as músicas. Aceita `NULL`. |

Invariantes: nenhuma pilha guarda `NULL`; `atual == NULL` implica histórico e avanço vazios. A mesma música pode aparecer em posições diferentes do histórico (A, B, A, B).
Segurança de falhas: em `anterior`/`avançar` o topo é consultado, a atual é empilhada no destino e só então a origem é desempilhada.

## M08 — Fila e ponteiro `fim`

| Operação | Delegação | Contrato |
|---|---|---|
| `fila_criar` | `lse_criar` | `NULL` em falha, liberando o parcial. |
| `fila_enfileirar` | `lse_inserir_fim` | 1 sucesso; 0 falha/`NULL` (estado preservado). **O(1)** após a otimização. |
| `fila_desenfileirar` | `lse_remover_inicio` | Devolve a carga sem liberá-la; `NULL` se vazia/`NULL`. O(1). |
| `fila_frente` | `lse_primeiro` | Não remove; `NULL` se vazia/`NULL`. O(1). |
| `fila_destruir` | `lse_destruir` | Callback opcional libera as cargas remanescentes; `NULL` sem efeito. O(n). |

### Invariantes da LSE com `fim` (revisão da M08)
- Vazia: `inicio == NULL`, `fim == NULL`, `tamanho == 0`.
- Não vazia: `inicio` e `fim` não nulos; `fim` alcançável a partir de `inicio`; `fim->prox == NULL`; exatamente `tamanho` nós.
- Um nó: `inicio == fim`.

### Como cada mutação preserva `fim`
| Operação | Atualização de `fim` |
|---|---|
| `lse_criar` | `fim = NULL`. |
| `lse_inserir_inicio` | Se a lista estava vazia (`fim == NULL`), `fim = novo`. |
| `lse_inserir_fim` | `fim->prox = novo` (ou `inicio = novo` se vazia) e `fim = novo`; sem percurso. |
| `lse_inserir_ordenado` | Se entrou no final (inclusive empates), `fim = novo`. |
| `lse_remover_inicio` | Se `inicio` virou `NULL`, `fim = NULL`. |
| `lse_remover` | Se o removido era `fim`, `fim = anterior` (`NULL` se era o único). |
| `lse_destruir` | Libera tudo; `fim` deixa de existir com a lista. |

Falhas de `malloc` ocorrem antes de qualquer ligação, portanto não alteram a lista nem `fim`.

### Complexidade
| Operação | Antes | Depois |
|---|---|---|
| Enfileirar / `lse_inserir_fim` | O(n) | O(1) |
| Desenfileirar / frente | O(1) | O(1) |
| Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
| Destruir | O(n) | O(n) |

Espaço extra: um ponteiro por lista, O(1). Justificativa por inspeção: `lse_inserir_fim` não contém laço; só usa `l->fim`.
