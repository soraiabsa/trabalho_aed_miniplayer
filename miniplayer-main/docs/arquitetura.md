# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas (preencher)
- Por que `void *`?
- Quem é dono das cargas?
- Como tratar referências compartilhadas?
- Quando adicionar ponteiro `fim`?

## M02 — Implementação inicial da LSE

Foi implementada a criação de uma lista vazia, a consulta de seu tamanho, a consulta do primeiro elemento e a destruição da lista vazia.

A estrutura interna continua em src/lse.c. O tipo t_elem não foi transferido para o cabeçalho lse.h, preservando o encapsulamento da implementação.

### Decisões técnicas
- Foi utilizada malloc para alocar a estrutura da lista.
- Os campos inicio e tamanho são inicializados com NULL e 0.
- A carga continua sendo representada por void *, permitindo armazenar diferentes tipos de dados.
- A destruição implementada nesta missão libera a estrutura de uma lista vazia.

## M03 — Construção e percurso da lista

Com `lse_inserir_inicio`, `lse_percorrer` e a nova `lse_destruir`, a lista passou a ter nós. O tipo `t_elem` continua **somente em `src/lse.c`**; `include/lse.h` expõe apenas `t_lse` (opaco) e os tipos de callback. A criação de nós ficou concentrada em uma função interna `static t_elem *criar_elem_lse(void *carga)`.

Encadeamento após inserir A, B e C no início (a última inserida vira a cabeça):

```
inicio ─► [C|•]──►[B|•]──►[A|NULL]      tamanho = 3
```

Percurso por callback: `lse_percorrer` caminha de `inicio` até `NULL` e chama `visitar(carga)`; a aplicação nunca vê um `t_elem`.

## M04 — Inserção no fim, busca e remoção

- `lse_inserir_fim` (nesta missão, sem ponteiro `fim`) percorre a cadeia até o último nó: O(n).
- `lse_buscar` e `lse_remover` usam o callback `t_comparador` (`comparar(carga, chave) == 0`); a lista não conhece `t_musica`.
- Ponteiros que mudam em cada remoção:

```
Remover a cabeça:   inicio ─► [A]─►[B]─►[C]      inicio = A->prox
Remover do meio B:  [A]─►[B]─►[C]                A->prox = B->prox
Remover a cauda C:  [A]─►[B]─►[C]                B->prox = NULL
Remover o único:    inicio ─► [A]                inicio = NULL, tamanho = 0
```

## M05 — Inserção ordenada

`lse_inserir_ordenado` mantém a lista ordenada sem reordenar tudo a cada inserção. Usa três ponteiros locais: `anterior`, `cam` (o "atual") e `novo`. O comparador é chamado como `cmp(carga_existente, carga_nova)`.

Pseudocódigo:

```
novo = criar_elem_lse(carga)          // falhou? retorna 0, lista intacta
anterior = NULL; cam = inicio
enquanto cam != NULL e cmp(cam->carga, carga) <= 0:
    anterior = cam; cam = cam->prox
novo->prox = cam
se anterior == NULL: inicio = novo    // vazia ou menor que todos
senao: anterior->prox = novo
tamanho++
```

Situações (inserindo N):

```
Vazia:    inicio=NULL                      → inicio ─► [N]─►NULL
Início:   inicio ─► [10]─►[20]   N=5       → inicio ─► [N]─►[10]─►[20]       (anterior=NULL)
Meio:     [10]─►[30]             N=20      → [10]─►[N]─►[30]                 (anterior=[10], cam=[30])
Fim:      [10]─►[20]─►NULL       N=40      → [10]─►[20]─►[N]─►NULL           (cam=NULL)
```
Empates: o laço avança também quando `cmp == 0`, então o novo nó fica **depois** dos iguais (estabilidade). Nenhum `t_elem` aparece em `lse.h`, e a inserção não copia cargas (nem `t_musica`).

Complexidade: tempo O(n) no pior caso (novo maior ou igual a todos) e O(1) no melhor (menor que o primeiro); espaço extra O(1) (um nó). Na M08, quando a inserção ocorre no final, `fim` também é atualizado.

## M06 — Pilha por composição

```
t_pilha ──contém──► t_lse ──► [topo]─►[ ]─►[ ]─►NULL
```
`struct pilha { t_lse *lista; }` é privada em `pilha.c`. O **topo é a cabeça da lista**, o que torna empilhar/desempilhar/topo O(1) via `lse_inserir_inicio`, `lse_remover_inicio` e `lse_primeiro`. `pilha.c` só usa a interface pública de `lse.h`: não há código de encadeamento duplicado.

## M07 — Histórico e navegação (`player`)

Novo módulo `player` (`include/player.h`, `src/player.c`) dependente apenas de `pilha` e `musica`:

```
t_player ─► atual ─────► t_musica (emprestada)
         ─► historico ─► t_pilha ─► músicas já tocadas
         ─► avanco ────► t_pilha ─► músicas "desfeitas" por anterior
```
Fluxo de uma transferência (`anterior`): consulta `topo(historico)` → empilha `atual` em `avanco` → só então desempilha `historico` e atualiza `atual`. Se o empilhamento falhar, nada foi alterado.

## M08 — Fila e ponteiro `fim`

```
t_fila ──contém──► t_lse:  inicio ─► [A]─►[B]─►[C]─►NULL
                                                ▲
                                     fim ───────┘   (privado em lse.c)
```
Fila A, B, C → duas retiradas (A, B) → inserir D: `inicio -> C -> D`, `fim -> D`. `fila.c` delega a `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`. A otimização afeta somente `struct lse` (campo `t_elem *fim`) e nenhuma API pública mudou.

Mapa final de dependências:
`player → pilha → lse`, `fila → lse`, `player → musica` (apenas a struct); `lse` não depende de nenhum outro módulo.

## Decisões técnicas — respostas (atualizado na M08)
- **Por que `void *`?** Para a lista, a pilha e a fila servirem a qualquer tipo (`int` nos testes, `t_musica` no player) sem duplicar código. O custo é perder verificação de tipos em tempo de compilação e exigir callbacks para comparar/destruir.
- **Quem é dono das cargas?** Quem as criou. A lista/pilha/fila só são donas dos **nós**; as cargas só são liberadas se for passado um callback destrutor em `*_destruir`. A biblioteca é dona das músicas.
- **Como tratar referências compartilhadas?** Histórico, avanço e fila guardam ponteiros emprestados e são destruídos com callback `NULL`. Antes de liberar uma música é preciso removê-la de fila e histórico (exclusão segura fica para a integração; ver diário M07).
- **Quando adicionar o ponteiro `fim`?** Quando uma operação frequente passa a depender do último nó: a fila enfileira no fim a cada operação, então na M08 trocou-se O(n) por O(1) ao custo de manter `fim` correto em todas as mutações.

## M09 — Fila de reprodução no `player`

```
t_player ─► atual ─────► t_musica (emprestada)
         ─► historico ─► t_pilha
         ─► avanco ────► t_pilha
         ─► fila ──────► t_fila ─► t_lse (frente = início)      [novo]
```
`player.c` usa apenas `pilha_*` e `fila_*`; nenhum nó é acessado. `player_proximo` consulta `fila_frente`, chama `player_reproduzir` (que pode falhar ao empilhar a atual) e só então `fila_desenfileirar`, que não aloca: a ordem preserva fila e estado em caso de falha. Navegação (`anterior`/`avançar`) e fila são independentes. Dependências: `player → pilha, fila → lse`, `player → musica`.

## M10 — Persistência (`persistencia`)

Módulo novo que depende só de `lse` e `musica`. `biblioteca_salvar` valida todos os registros com `lse_percorrer` **antes** de `fopen("w")` e grava com um segundo percurso; o contexto (`FILE *`, indicador de erro) é uma `static` privada, não reentrante. `biblioteca_carregar` lê por `fgetc` (detecta NUL e linha > 255 bytes), separa quatro campos, converte com `strtol` (intervalo e consumo integral), cria cada música e insere com `lse_inserir_fim`; em erro destrói a música não inserida e a lista parcial com `musica_destruir`. Nenhum ponteiro, nó ou struct binária é gravado.

## M11 — Aplicação integrada

`miniplayer_executar` (em `miniplayer.c`) mantém dois objetos locais: `biblioteca` (dona das músicas) e `player` (só referências). Não foi criado TAD novo.

- **Carregar:** carrega nova biblioteca → cria novo player → só então destrói o player antigo e depois a biblioteca antiga. Qualquer falha preserva a sessão.
- **Sair:** salva a biblioteca (erro de gravação pergunta se deve sair mesmo assim) e destrói o player **antes** da biblioteca.
- **Arquivo padrão inválido na inicialização:** biblioteca vazia e salvamento automático desativado para não destruir o arquivo; a opção 11 reativa o salvamento no caminho padrão.
- **IDs duplicados:** o cadastro os recusa; arquivos carregados podem tê-los (M10 não exige unicidade). Busca/seleção/enfileiramento por ID usam a primeira ocorrência; a listagem exibe a posição.
- `Makefile`: alvo `build/miniplayer` agora liga todos os módulos.
