# Relatório de testes

## Testes executados

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | ID 1, título "Teste", artista "Artista", duração 180 | Ponteiro não nulo e campos corretos | Teste aprovado: test_musica: OK | Aprovado |
| T02 | M01 | musica_destruir | Liberação da música criada no T01 | Liberar a memória alocada | Função executada durante o teste, sem erro aparente | Aprovado |
| T03 | Geral | Compilação | Comando make | Compilar o programa | Compilação concluída | Aprovado |
| T04 | Geral | Testes gerais | Comando make test | Executar todos os testes | test_musica passou; test_lse falhou em assert(l != NULL) | Pendente |

## Casos-limite

- Estrutura vazia: não aplicável diretamente ao módulo de música da M01. Será avaliado nas missões de LSE.
- Estrutura com um elemento: foi criada uma música no teste T01, mas não foi testada uma estrutura de dados com um elemento.
- Chave inexistente: não aplicável às funções de criação e destruição de música.
- Falha de alocação (discutir estratégia de simulação): musica_criar verifica se malloc retorna NULL, mas a falha de alocação ainda não foi simulada em teste.

## Memória

### Comandos de compilação e testes

- make build/test_musica
- ./build/test_musica
- make
- make test

### Ferramentas utilizadas

- Linguagem C.
- GCC (compilador).
- GNU Make.
- Linux.
- Editor Nano.
- Git (controle de versão).

### Problemas corrigidos

- As funções musica_criar e musica_destruir estavam como stubs.
- Foi implementada a alocação dinâmica com malloc.
- Foi implementada a cópia dos dados de título e artista.
- Foi implementada a liberação de memória com free.
- Avisos de compilação causados por comentários antigos foram corrigidos.

### Problemas pendentes

- O teste da LSE falhou porque lse_criar ainda não está implementada.
- Os testes de pilha e fila ainda precisam ser verificados individualmente.


## M02 — Testes da lista vazia

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T05 | M02 | lse_criar | Criação de lista vazia | Ponteiro não nulo | Lista criada com sucesso | Aprovado |
| T06 | M02 | lse_tamanho | Lista recém-criada | Retornar 0 | Retornou 0 | Aprovado |
| T07 | M02 | lse_primeiro | Lista vazia | Retornar NULL | Retornou NULL | Aprovado |
| T08 | M02 | lse_destruir | Lista vazia e destruidor NULL | Liberar a estrutura sem erro | Função executada sem erro aparente | Aprovado |

### Comando utilizado

- make -f missoes/M02/Makefile.incremental test_m02

### Resultado

O teste incremental foi executado sem alterações no arquivo TESTE_INCREMENTAL_M02.c e apresentou a mensagem:

M02: teste de contrato passou.

A execução do teste antes da implementação não foi registrada neste relatório.


## M03 a M08 — Testes executados (28/11 a 02/12/2026)

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T09 | M03 | lse_percorrer / build | make test_m03 antes de implementar | Falhar (esperado pelo enunciado) | `undefined reference to lse_percorrer` | Falha esperada |
| T10 | M03 | lse_tamanho/primeiro/percorrer | Lista vazia; percurso com lista/callback NULL | tamanho 0, primeiro NULL, 0 visitas, sem erro | Conforme esperado | Aprovado |
| T11 | M03 | lse_inserir_inicio + percorrer | 1 elemento e depois 3 elementos (A, B, C) | Ordem C, B, A; primeiro = último inserido | Conforme esperado | Aprovado |
| T12 | M03 | carga genérica | `int`, `t_musica` e carga NULL | Funciona sem a lista conhecer o tipo; NULL aceito | Conforme esperado | Aprovado |
| T13 | M03 | lse_destruir | Callback com 3 cargas do heap; lista vazia; callback NULL | 3 chamadas; 0 chamadas; cargas da pilha intactas | Conforme esperado | Aprovado |
| T14 | M03 | robustez | `lse_inserir_inicio(NULL,NULL)`; `lse_destruir(NULL,NULL)` | Retorna 0; sem acesso inválido | Conforme esperado | Aprovado |
| T15 | M03 | regressão | make test_m02 | Continua aprovado | `M02: teste de contrato passou.` | Aprovado |
| T16 | M04 | lse_inserir_fim (build/estado M03) | make test_m04 só com M03 | Falhar (esperado) | `Assertion 'lse_inserir_fim(l,&a)==1' failed` | Falha esperada |
| T17 | M04 | lse_inserir_fim | Lista vazia e não vazia (a, b, c) | Ordem preservada; tamanho correto | Conforme esperado | Aprovado |
| T18 | M04 | lse_buscar | Primeiro, intermediário, último e ausente | Carga correta ou NULL; lista inalterada | Conforme esperado | Aprovado |
| T19 | M04 | lse_remover | Meio, fim, início, único; chave inexistente | Carga devolvida; ligações e tamanho corretos | Conforme esperado | Aprovado |
| T20 | M04 | lse_remover | Chave duplicada (5, 5, 8) | Só a primeira ocorrência sai | Conforme esperado | Aprovado |
| T21 | M04 | lse_remover_inicio | Lista vazia, com elementos, único, reinserção | NULL na vazia; ordem correta | Conforme esperado | Aprovado |
| T22 | M04 | genérico | Registro `t_musica` buscado/removido por `id` | Sem código de música em `lse.c` | Conforme esperado | Aprovado |
| T23 | M04 | argumentos inválidos | Lista NULL, callback NULL, lista vazia | 0 / NULL, sem acesso indevido | Conforme esperado | Aprovado |
| T24 | M04 | regressão | make test_m02 e test_m03 | Aprovados | Aprovados | Aprovado |
| T25 | M05 | lse_inserir_ordenado | `make test_m05` antes de implementar (operação devolvendo 0) | Falhar (esperado) | `Assertion 'lse_inserir_ordenado(l, &v20, comparar_int) == 1' failed` | Falha esperada |
| T25a | M05 | lse_inserir_ordenado | Vazia, início, meio, fim e menor de todos (inteiros 20, 10, 40, 30, 5) | Lista crescente após cada inserção; `tamanho` correto | Conforme esperado | Aprovado |
| T26 | M05 | lse_inserir_ordenado | Duplicados estáveis (registros id 10: primeira, segunda, terceira; id 5: menor) | menor, primeira, segunda, terceira; busca devolve a primeira | Conforme esperado | Aprovado |
| T27 | M05 | lse_inserir_ordenado | Argumentos inválidos (lista NULL, comparador NULL) e remoção seguida de reinserção | Retorna 0 sem alterar a lista; reinserção mantém a ordem | Conforme esperado | Aprovado |
| T28 | M05 | lse_inserir_ordenado (teste próprio) | `tests/test_lse_ordenado.c`: ordem com `int`, empates 5,5,5, músicas por `id` | Ordem crescente, estável; remoção correta | `test_lse_ordenado: OK` | Aprovado |
| T28a | M05 | regressão | `make test_m03` e `make test_m04` após a M05 | Aprovados | Aprovados | Aprovado |
| T29 | M06 | pilha (stub) | make test_m06 antes | Falhar (esperado) | `Assertion 'p' failed` (stub devolve NULL) | Falha esperada |
| T30 | M06 | LIFO / topo | Empilhar A,B; topo; desempilhar; intercalar | Ordem LIFO; topo não remove | `M06: todos os testes passaram.` | Aprovado |
| T31 | M06 | propriedade | Destruir com callback (2 cargas restantes) e sem callback | 2 liberações; NULL preserva | Conforme esperado | Aprovado |
| T32 | M06 | pilha_* inválidos | Pilha NULL | 0 / NULL; destruir NULL sem efeito | Conforme esperado | Aprovado |
| T33 | M06 | intercalação (teste próprio) | A,B,C; topo; desempilhar; D; esvaziar; 100 elementos | Saída D,B,A; LIFO estrito | `test_pilha_intercalacao: OK` | Aprovado |
| T34 | M07 | player (build) | make test_m07 antes de criar o módulo | Falhar (esperado) | `No rule to make target 'src/player.c'` | Falha esperada |
| T35 | M07 | player_* | Navegação, limites, ramificação, mesma música | Tabela do enunciado | `M07: todos os testes passaram.` | Aprovado |
| T36 | M07 | player_* | Dois players independentes; entradas NULL | Sem interferência; 0/NULL | Conforme esperado | Aprovado |
| T37 | M07 | tabela do enunciado (teste próprio) | A,B,C → anterior ×2 → avançar → D | Atual e pilhas conforme a tabela | `test_player: OK` | Aprovado |
| T38 | M07 | mesma música repetida (teste próprio) | A,B,A,B,A; anterior ×4; avançar; reproduzir atual | Mesma música em posições distintas; avanço preservado | `test_player: OK` | Aprovado |
| T39 | M07 | propriedade (teste próprio) | Músicas do heap, `player_destruir`, depois `musica_destruir` | Músicas intactas; sem double free | Sem erros no ASan | Aprovado |
| T40 | M08 | fila (stub) | make test_m08 antes | Falhar (esperado) | `Assertion 'f&&g' failed` | Falha esperada |
| T41 | M08 | fila (etapa A, sem fim) | FIFO, duas filas, destruir com callback, lista mista | Aprovado; enfileirar O(n) | `M08: testes aprovados` | Aprovado |
| T42 | M08 | LSE com fim (etapa B) | Mesmos testes após acrescentar `fim` | Aprovado; enfileirar O(1) | `M08: testes aprovados` | Aprovado |
| T43 | M08 | sequências mistas (teste próprio) | 2000 operações pseudoaleatórias (início, fim, remover, buscar) vs. modelo em vetor | Lista idêntica ao modelo a cada passo | `test_lse_fim: OK` | Aprovado |
| T44 | M08 | mutação de verificação | Remover a atualização de `fim` em `lse_remover` | Os testes devem detectar | `test_lse_fim` (ASan: use-after-free) e `test_m08` falharam (código revertido) | Aprovado |
| T45 | M08 | falha de alocação (teste próprio) | `__wrap_malloc` falha na k-ésima chamada em LSE, pilha, fila, player, música | 0/NULL, estado preservado, sem vazamento parcial | `test_falha_alocacao: OK` | Aprovado |
| T46 | Geral | regressão final | make test_missoes | M02…M08 aprovados | Todos aprovados | Aprovado |
| T47 | Geral | make test | Todos os testes da raiz | Aprovados | 9 executáveis OK (substitui o T04 pendente) | Aprovado |
| T48 | Geral | sanitizers | Todos os testes com `-fsanitize=address,undefined` | Sem erros nem vazamentos | Sem relatos | Aprovado |
| T49 | Geral | compilação | `-std=c11 -Wall -Wextra -Wpedantic` | Sem avisos | Sem avisos | Aprovado |

O T04 (`make test` com `test_lse` falhando) foi superado: com `lse_criar`/`lse_remover_inicio` implementadas, `make test` passa por completo.

## M03 a M08 — Casos-limite

- **Estrutura vazia:** tamanho 0, `lse_primeiro`/`remover_inicio`/`desenfileirar`/`desempilhar`/`frente`/`topo` devolvem `NULL`; percurso não chama o callback.
- **Estrutura com um elemento:** inserção, remoção do único (zera `inicio` e `fim`), reinserção depois de esvaziar.
- **Chave inexistente:** `lse_buscar` e `lse_remover` devolvem `NULL` e não alteram a lista.
- **Chave duplicada:** só a primeira ocorrência é removida.
- **Argumentos inválidos:** lista/pilha/fila/player `NULL`, comparador `NULL` e música `NULL`.
- **Carga `NULL`:** aceita na lista, mas ambígua com "vazio/não encontrado"; os testes de busca, remoção, pilha, fila e player usam cargas não nulas.
- **Empates na inserção ordenada:** nova carga entra depois dos iguais e `fim` é atualizado.
- **Falha de alocação (estratégia de simulação):** `tests/test_falha_alocacao.c` é linkado com `-Wl,--wrap=malloc`; o `__wrap_malloc` devolve `NULL` na k-ésima chamada. Cobre `lse_criar`, `lse_inserir_*`, `pilha_criar/empilhar`, `fila_criar/enfileirar`, `player_criar` (5 pontos de falha) e `player_reproduzir/anterior/avancar` (estado preservado). Esta simulação substitui a pendência "falha de alocação ainda não foi simulada" da M01 (também cobre `musica_criar`).

## M03 a M08 — Memória

### Comandos
- `make`, `make test`, `make test_missoes` e, individualmente, `make test_m03` … `make test_m08`.
- Com sanitizers (exemplo): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_player.c src/player.c src/pilha.c src/lse.c src/musica.c -o build/san && ./build/san`.

### Ferramentas adicionais
- AddressSanitizer, UndefinedBehaviorSanitizer e LeakSanitizer (do GCC). O Valgrind não estava disponível no ambiente.

### Problemas corrigidos
- `lse.h` e `fila.h` com rascunhos de implementação foram restaurados para declarações.
- `lse_inserir_inicio` do rascunho usava `==` no lugar de `=`; `lse_destruir` usava variável não declarada e chamava o callback sem testar `NULL`.
- `musica.c` usava `assert` e `printf` sem os `#include`.
- Os pacotes das missões estavam em pastas aninhadas e foram movidos para `missoes/Mxx/`.
- `test_m04.c` precisou de `#include "musica.h"` e de inicializador completo (aviso `-Wextra`).

### Problemas pendentes
- M09 em diante (integração do MiniPlayer, arquivos, apresentação) não foram implementados: o pacote não traz enunciado.
- Exclusão segura de músicas (remover referências em fila/histórico) ainda não existe.
- Sem o Valgrind; a verificação de vazamentos foi feita com LeakSanitizer.

## M09 a M11 — Testes executados (resultados reais desta execução)

| ID | Missão | Comando / cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|
| T50 | M09 | `make test_m09` antes da implementação | Falha (esperado) | `undefined reference to player_enfileirar` (erro de link) | Falha esperada |
| T51 | M09 | `make test_m09` (tabela do enunciado, duplicatas, fila vazia, NULL) | Aprovado | `M09: testes aprovados.` | Aprovado |
| T52 | M09 | `build/test_player_fila` (teste próprio, `--wrap=malloc`): `player_criar` falhando em cada uma das 7 alocações; falha em `player_enfileirar`; falha ao empilhar a atual em `player_proximo`; frente igual à atual | `NULL`/0, fila e estado preservados | `test_player_fila: OK` | Aprovado |
| T53 | M10 | `make test_m10` | Aprovado | `M10: testes passaram` | Aprovado |
| T54 | M10 | `build/test_persistencia` (próprio): ida e volta com INT_MIN/INT_MAX, 79 bytes, duplicatas; 80 bytes, CR/LF/`;`/vazio/sem NUL/duração negativa/carga `NULL` no salvar; `+5`, espaços, `+`, `0x10`, overflow, CRLF, 2ª linha inválida no carregar; arquivo existente intacto após salvar inválido | Conforme contrato | `test_persistencia: OK` | Aprovado |
| T55 | M11 | `make test_m11` (cenário A,B,C do enunciado + ciclo salvar/carregar) | Aprovado | `M11: integracao aprovada` | Aprovado |
| T56 | M11 | `make test_m11_san` (ASan + UBSan, `detect_leaks=1`) | Sem relatos | `M11: integracao aprovada`, sem relatos | Aprovado |
| T57 | M11 | `build/test_integracao_final` (próprio): biblioteca vazia; IDs repetidos; mesma música 3× na fila; arquivo inválido não afeta sessão em uso | Conforme contrato | `test_integracao_final: OK` | Aprovado |
| T58 | Geral | `make clean && make` | Sem avisos (`-Wall -Wextra -Wpedantic`) | 0 avisos | Aprovado |
| T59 | Geral | `make test` (12 executáveis da raiz) | Todos aprovados | Todos `OK`, exit 0 | Aprovado |
| T60 | Geral | `make test_missoes` (M02 a M11) | Todos aprovados | M02…M11 aprovados, exit 0 | Aprovado |
| T61 | Geral | Todos os testes da raiz e M03–M10 recompilados com `-fsanitize=address,undefined` e `detect_leaks=1` | Sem relatos | Todos exit 0, sem relatos | Aprovado |
| T62 | M11 | Programa, execução 1: cadastrar 3 músicas, ID repetido recusado, selecionar, enfileirar 2, próxima/anterior/avançar, sair | Arquivo `data/biblioteca.txt` com 3 linhas | `1;Aquarela;Toquinho;240`, `2;Asa Branca;Luiz Gonzaga;180`, `3;Garota de Ipanema;Tom Jobim;200` | Aprovado |
| T63 | M11 | Programa, execução 2 (novo processo): `Biblioteca carregada de data/biblioteca.txt (3 musicas).`, listar, tocar, fila, anterior/avançar | Mesmas músicas, mesma ordem | Conforme esperado | Aprovado |
| T64 | M11 | Opção 12 com arquivo inexistente e com `1;A;B;1` / `2;C;D;x` | `Erro ao carregar: sessao preservada.`; lista, atual e próxima inalteradas | Conforme esperado | Aprovado |
| T65 | M11 | Opção 12 com arquivo válido de 1 música | Biblioteca substituída, player vazio | `Biblioteca carregada (1 musicas); player reiniciado.`; atual: nenhuma; fila vazia | Aprovado |
| T66 | M11 | `data/biblioteca.txt` inválido na inicialização, depois sair | Aviso; arquivo não sobrescrito | Arquivo mantido (`1;A;B;x`) | Aprovado |
| T67 | M11 | Fim da entrada (EOF) sem "Sair"; linha de 600 caracteres | Salva ao encerrar; `Entrada longa demais.` | Conforme esperado | Aprovado |
| T68 | M11 | Programa sob ASan/UBSan/LeakSanitizer nos cenários T62–T67 | Sem relatos | exit 0, sem relatos | Aprovado |

## M09 a M11 — Casos-limite, falhas e limitações

- **Falha de alocação:** simulada para o player (T52). Para `persistencia` e para a aplicação não há injeção de falha de alocação nem de escrita tardia; a limpeza em erro foi conferida por inspeção e pelos testes de arquivos inválidos sob LeakSanitizer.
- **`test_falha_alocacao` (M08):** o laço antigo cobre os 5 primeiros pontos de `player_criar`; hoje são 7 alocações. O teste continua aprovado sem alteração; os pontos 6 e 7 estão em `test_player_fila`.
- **Menu:** a aplicação foi exercitada por roteiros de entrada (T62–T68), não por teste automatizado.
- **Pendências:** M12; commits Git não realizados; sem Valgrind (LeakSanitizer usado).
