# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis:
   ANA SORAIA BARROSO SILVA( fez o código )e
   Gabriel Lucas Araújo Matos (verificou e corrigiu)
- Objetivo:Implementar a criação e a exclusão de músicas, utilizando alocação dinâmica de memória.


- O que implementamos:
- Implementação da função `musica_criar()`.
- Alocação dinâmica de memória com `malloc()`.
- Verificação de ponteiros nulos.
- Verificação do limite de tamanho dos campos de texto.
- Cópia dos dados para a estrutura `t_musica`.
- Implementação da função `musica_destruir()` utilizando `free()`


- Decisão técnica e justificativa:

Foi utilizada a alocação dinâmica para criar cada música, permitindo que a estrutura seja armazenada e liberada conforme a necessidade do programa.

Também foram verificadas as strings recebidas para evitar que ultrapassem a capacidade dos campos `titulo` e `artista`.

- Problema encontrado e solução:
Durante a implementação, comentários antigos do código inicial foram mantidos junto ao novo código, gerando avisos de compilação. O arquivo foi corrigido e compilado novamente sem esses avisos.


- Evidências de testes:
- `make build/test_musica && ./build/test_musica`: aprovado.
- `make`: compilação do programa principal concluída.
- `make test`: o teste de música passou, mas o teste da LSE falhou porque `lse_criar()` ainda não foi implementada.


- Próxima ação:
Registrar os contratos das funções implementadas e continuar a implementação das estruturas de dados previstas nas próximas missões.

## Missão M02 — 20/11

- Integrante: ANA SORAIA BARROSO SILVA (fez o código ) E Gabriel Lucas Araújo Matos(corrigiu e verificou)
- Objetivo: implementar a criação, as consultas e a destruição de uma lista vazia.

### O que foi implementado
- Função lse_criar(), utilizando malloc.
- Inicialização de inicio com NULL e tamanho com 0.
- Função lse_tamanho().
- Função lse_primeiro().
- Função lse_destruir() para liberar a lista vazia.

### Decisões técnicas
A estrutura interna da lista e o tipo t_elem foram mantidos em src/lse.c, sem expor seus detalhes em lse.h.

A lista foi inicializada sem nós e com tamanho igual a zero. A função de destruição libera a estrutura da lista sem tentar liberar cargas de terceiros.

## Missão M03 
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: construir e percorrer a lista (inserir no início, percorrer por callback, destruir nós e cargas).
- O que implementamos: `criar_elem_lse` (interna), `lse_inserir_inicio`, `lse_percorrer`, nova `lse_destruir`; declaração de `lse_percorrer` em `lse.h`. Escrevemos `test_m03.c` (os espaços `assert(1==0)` eram marcadores de teste a completar).
- Decisões técnicas e justificativas:
  - `t_elem` permanece só em `lse.c`; `lse.h` só tem o tipo opaco e os callbacks.
  - Carga `NULL` é aceita em `lse_inserir_inicio` (decisão registrada em `contratos.md`), com a ambiguidade de `lse_primeiro` documentada.
  - Quem libera o quê: a lista libera os nós; as cargas só são liberadas pelo callback de `lse_destruir`.
- Problemas encontrados e soluções:
  - Ao retomar, `include/lse.h` e `include/fila.h` continham trechos de implementação de rascunho e `lse.c` não compilava (`prox` não declarada, `==` no lugar de `=` em `lista->inicio == novo`, `cam->` incompleto, callback chamado sem checar `NULL`). Restauramos os cabeçalhos ao formato do kit (só declarações) e reescrevemos as funções.
  - O pacote da missão estava em `missoes/MiniPlayer_M03_Incremental/missoes/M03/`, mas o Makefile espera `missoes/M03/`; movemos a pasta.
  - O enunciado escreve `t_visitar` no protótipo e `t_lse_visitar` no typedef; usamos `t_lse_visitar`.
- Evidências de testes:
  - **Antes:** `make test_m03` não linkava (`undefined reference to 'lse_percorrer'`).
  - **Depois:** `make test_m03` → `M03: todos os testes passaram.`; `make test_m02` continua aprovado.
- Próxima ação: iniciar a M04 (inserir no fim, buscar, remover).

## Missão M04 
- Integrantes e papéis: **Gabriel Lucas Araújo Matos** (codificação) e **ANA SORAIA BARROSO SILVA** (revisão).
- Objetivo: inserção no fim, busca e remoção com callback de comparação.
- O que implementamos: `lse_inserir_fim` (percorrendo a cadeia, O(n)), `lse_remover_inicio`, `lse_buscar`, `lse_remover`. Completamos os testes marcados como "implementar" em `test_m04.c` (inserção no fim, busca, remoção meio/fim/início/único, duplicadas e `remover_inicio`) sem alterar as asserções fornecidas.
- Decisões técnicas e justificativas: remoção com ponteiro `anterior`; `lse_remover` só remove a primeira ocorrência e libera só o nó; busca/remoção não usam cargas `NULL` (ambiguidade documentada; ver `contratos.md` para a proposta de API futura).
- Problemas encontrados e soluções:
  - `test_m04.c` usa `t_musica` sem incluir `musica.h` → acrescentamos o include (só a struct; a lista continua sem depender de música).
  - Aviso `-Wextra` por inicializador incompleto em `t_musica a={11,"A"}` → completado com `{11,"A","",0}`.
  - Na checagem do `make test` descobrimos que `musica.c` usava `assert`/`printf` sem os `#include` (`musica_imprimir`) → incluímos `<assert.h>` e `<stdio.h>` e declaramos `musica_imprimir` em `musica.h`.
- Evidências de testes:
  - **Antes (lista só com M03):** `Assertion 'lse_inserir_fim(l,&a)==1' failed` (`test_m04.c:34`).
  - **Depois:** `M04: todos os testes passaram.`; regressão M02 e M03 aprovada.
- Próxima ação: inserção ordenada (M05) e pilha (M06).

## Missão M05 
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: inserção ordenada genérica na LSE, com testes e regressão das missões anteriores.
- O que implementamos: `lse_inserir_ordenado` em `src/lse.c` (ponteiros `anterior`, atual e `novo`; ordem crescente; estável em empates). Instalamos o pacote `missoes/M05/` e completamos os três testes marcados com `assert(1==0)` em `test_m05.c` (vazia/início/meio/fim, duplicados estáveis, inválidos e reinserção). Um teste extra com `int` e `t_musica` ficou em `tests/test_lse_ordenado.c`.
- Decisões técnicas e justificativas:
  - O comparador recebe `(carga_existente, carga_nova)`; o laço avança enquanto `cmp <= 0`, o que põe o novo elemento depois dos iguais (estabilidade).
  - O nó é alocado antes de mexer em qualquer ponteiro; assim uma falha de `malloc` deixa a lista intacta.
  - Acrescentamos `typedef t_comparador t_lse_comparador;` porque o enunciado usa esse nome.
- Problemas encontrados e soluções: dúvida sobre o critério de empate, resolvida pelo enunciado ("depois dos já existentes") e confirmada depois pelo `test_m08` (a carga `d` sai antes de `e`).
- Evidências de testes:
  - **Antes** (com `lse_inserir_ordenado` devolvendo 0): `Assertion 'lse_inserir_ordenado(l, &v20, comparar_int) == 1' failed` (`test_m05.c:35`).
  - **Depois:** `make test_m05` → `M05: todos os testes passaram.`; regressão M03/M04 aprovada.
- Reflexão:
  - *Por que inserir no início é O(1) e ordenado pode ser O(n)?* No início só se altera `inicio`; na ordenada é preciso percorrer até achar a posição.
  - *Risco de critérios diferentes na mesma lista?* A lista deixa de estar ordenada para algum dos critérios e a posição calculada passa a ser inconsistente.
  - *Como ordenar por título, duração ou id sem mudar `lse.c`?* Passando outro comparador; a lista só conhece `void *` e o callback.
  - *Ordem relativa de chaves iguais?* Preserva a ordem de chegada.
- Próxima ação: pilha.

## Missão M06 
- Integrantes e papéis: **Gabriel Lucas Araújo Matos** (codificação) e **ANA SORAIA BARROSO SILVA** (revisão).
- Objetivo: TAD Pilha por composição com a LSE.
- O que implementamos: `pilha_criar` (libera a alocação parcial se `lse_criar` falhar), `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo`, `pilha_destruir`, todas delegando à interface pública de `lse.h`. Teste próprio: `tests/test_pilha_intercalacao.c`.
- Decisões técnicas: topo = cabeça da lista; `struct pilha` privada; nenhum acesso a `t_elem`.
- Problemas encontrados e soluções: nenhum.
- Evidências de testes: **antes** `Assertion 'p' failed` (stub devolvia `NULL`); **depois** `M06: todos os testes passaram.` e `test_pilha_intercalacao: OK`.
- Reflexão:
  - *Por que O(1)?* Inserir/remover na cabeça só altera `inicio`. Remover no fim de uma LSE exige achar o penúltimo nó: O(n).
  - *Por que o topo não remove?* Consulta e remoção têm contratos distintos; o chamador precisa olhar sem alterar a estrutura.
  - *Por que destruir a pilha do histórico não libera as músicas?* A biblioteca é a dona delas; a pilha guarda referências emprestadas, e liberar causaria *double free* e referências pendentes.
  - *Composição × duplicação:* a pilha **usa** a lista pela interface pública; duplicar seria reescrever o encadeamento dentro da pilha.
- Próxima ação: histórico (player).

## Missão M07 
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: navegação anterior/avançar com duas pilhas.
- O que implementamos: `include/player.h` e `src/player.c` (`player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir`). Teste próprio: `tests/test_player.c`.
- Decisões técnicas:
  - Função interna `transferir(origem, destino)`: consulta o topo, empilha a atual no destino e só então desempilha a origem; assim uma falha de `malloc` deixa o estado intacto.
  - Selecionar a mesma referência é sucesso sem alterar nada (inclusive o avanço).
  - `player_destruir` usa callback `NULL`: nunca libera músicas.
- Problemas encontrados e soluções: o teste não compilava antes de existir o módulo (`No rule to make target 'src/player.c'`), como previsto no enunciado.
- Evidências de testes: **depois** `M07: todos os testes passaram.`; `test_player: OK` (tabela do enunciado, mesma música em posições distintas, músicas do heap preservadas após `player_destruir`). Falhas de alocação simuladas em `tests/test_falha_alocacao.c` (ver relatório).
- Reflexão:
  - *Por que anterior/avançar são O(1)?* Cada um faz uma consulta, um empilhamento e um desempilhamento, todos O(1).
  - *Por que `reproduzir` pode custar O(k)?* Esvaziar o avanço desempilha as k referências.
  - *Como evitar referências pendentes se a biblioteca excluir uma música?* Antes de `musica_destruir`, remover a música de histórico, avanço e atual (operação a ser criada na integração) ou deixar a biblioteca invalidar o player.
  - *A mesma música pode aparecer em várias posições do histórico?* Sim (A, B, A, B); testado.
- Próxima ação: fila e otimização da LSE.

## Missão M08 
- Integrantes e papéis: **Gabriel Lucas Araújo Matos** (codificação) e **ANA SORAIA BARROSO SILVA** (revisão).
- Objetivo: fila FIFO por composição e inserção no fim em O(1).
- O que implementamos:
  - **Etapa A:** `fila_criar`, `fila_enfileirar` (`lse_inserir_fim`), `fila_desenfileirar`, `fila_frente`, `fila_destruir`.
  - **Etapa B:** campo privado `t_elem *fim` em `struct lse`; revisão de criar, inserir início/fim/ordenado, remover início/por chave e destruir. Testes próprios: `tests/test_lse_fim.c` (2000 operações aleatórias comparadas com um modelo em vetor) e `tests/test_falha_alocacao.c`.
- Decisões técnicas: `fim` só aparece em `lse.c` (nenhuma API mudou); remover o último atualiza `fim = anterior`; remover o único zera `inicio` e `fim`; inserção ordenada no final atualiza `fim`, inclusive em empates.
- Problemas encontrados e soluções:
  - No teste de alocação contamos mal as chamadas a `malloc` de `player_criar` (são 5, não 6); corrigimos o teste, não o código.
  - Para provar que os testes protegem `fim`, removemos temporariamente a atualização de `fim` em `lse_remover`: `test_lse_fim` e `test_m08` falharam, como esperado. A mutação foi revertida.
- Evidências de testes:
  - **Antes da fila:** `Assertion 'f&&g' failed` (stub).
  - **Etapa A (sem `fim`):** `M08: testes aprovados`. Enfileirar era O(n).
  - **Etapa B (com `fim`):** `M08: testes aprovados`; `make test_missoes` aprovado.
- Justificativa por inspeção: `lse_inserir_fim` não tem laço; liga o novo nó a `l->fim->prox`. Testes funcionais não provam complexidade, por isso a inspeção.
- Próxima ação: regressão final, análise de memória e atualização dos documentos.

## Dia 5 — 02/12 (quarta-feira)

- Integrantes e papéis: **Gabriel Lucas Araújo Matos** (execução e revisão dos testes) e **ANA SORAIA BARROSO SILVA** (documentação).
- Atividades:
  - Integramos os Makefiles das missões ao `Makefile` principal (`-include $(wildcard missoes/M*/Makefile.incremental)` e alvo `test_missoes`) e acrescentamos os testes próprios ao `make test`.
  - Rodamos `make`, `make test` e `make test_missoes`; repetimos todos os testes com `-fsanitize=address,undefined` (inclui LeakSanitizer): sem erros nem vazamentos.
  - Atualizamos README, arquitetura, contratos e relatório de testes; marcamos os checklists das missões.
- Pendências: M09 (integração do MiniPlayer: biblioteca, fila de reprodução e player em `miniplayer.c`) e exclusão segura de músicas (remover referências de fila/histórico antes de liberar). Esses itens não têm enunciado no pacote e **não foram implementados**.
- Commits: sugerimos um commit por missão (`M03: ...` até `M08: ...`) e um de fechamento; não foram executados neste registro.

## Missão M09 — 02/12
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: integrar a fila FIFO da M08 ao `player` da M07.
- O que implementamos: `player_enfileirar`, `player_proxima` e `player_proximo` (declarados em `include/player.h`); campo privado `t_fila *fila` em `src/player.c`, com criação e destruição atualizadas (falha em qualquer alocação libera o que já existe). Teste próprio: `tests/test_player_fila.c`.
- Decisões técnicas: `player_proximo` consulta a frente, chama `player_reproduzir` e só então `fila_desenfileirar`; assim, falha ao empilhar a atual deixa fila e estado intactos. Fila e navegação são independentes.
- Problemas e soluções: `player.c` passou a depender de `fila.c`, e as regras antigas `test_player` (Makefile) e `test_m07_incremental` (M07) não o ligavam (erro de link). Sem editar essas regras, acrescentamos duas linhas de dependência (`src/fila.c`) no fim do `Makefile` raiz.
- Evidências: antes, `make test_m09` falhou com `undefined reference to player_enfileirar`; depois, `M09: testes aprovados.` e `test_player_fila: OK` (inclui falha de `malloc` simulada).
- Próxima ação: persistência.

## Missão M10 — 04/12
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: salvar e carregar a biblioteca em arquivo textual.
- O que implementamos: `include/persistencia.h` e `src/persistencia.c` (`biblioteca_salvar`, `biblioteca_carregar`). Teste próprio: `tests/test_persistencia.c`.
- Decisões técnicas: validação de todos os registros antes de `fopen("w")` (registro inválido não destrói o arquivo anterior); contexto de salvamento como `static` privada (não reentrante); leitura por `fgetc` para detectar NUL e excesso de 255 bytes; conversão de inteiros com `strtol` exigindo primeiro caractere sinal/dígito (evita o espaço inicial aceito por `strtol`), `errno`, consumo integral e intervalo de `int`; em erro, a música ainda não inserida e a lista parcial são destruídas.
- Problemas e soluções: antes de existir o módulo o teste não compilava (`persistencia.h` inexistente), como previsto.
- Evidências: `make test_m10` → `M10: testes passaram`; `test_persistencia: OK`; ASan/UBSan/LeakSanitizer sem relatos.
- Limites: erro de E/S pode deixar arquivo parcial; sem gravação atômica; os testes não injetam falha de alocação nem de escrita tardia no módulo de persistência.
- Próxima ação: integração e testes finais.

## Missão M11 — 07/12
- Integrantes e papéis: **ANA SORAIA BARROSO SILVA** (codificação) e **Gabriel Lucas Araújo Matos** (revisão).
- Objetivo: aplicação executável integrada, regressão e testes finais.
- O que implementamos: `miniplayer_executar` em `src/miniplayer.c` (menu: cadastrar, listar, localizar por ID, selecionar, atual, enfileirar, próxima, consumir fila, anterior, avançar, salvar, carregar, sair); `main.c` chama a aplicação; alvo `build/miniplayer` do `Makefile` liga todos os módulos. Teste próprio: `tests/test_integracao_final.c`. Alvos `test_m11` e `test_m11_san` já existiam.
- Decisões técnicas: carregar prepara nova biblioteca e novo player antes de substituir os antigos; sair salva e destrói o player antes da biblioteca; arquivo padrão existente porém inválido na inicialização desativa o salvamento automático; cadastro recusa IDs repetidos; sem exclusão de músicas.
- Evidências: ver `docs/relatorio-testes.md` (T50 em diante), incluindo duas execuções do programa e arquivo inválido com sessão preservada.
- Pendências: M12 (apresentação/ensaio); commits não foram feitos (o pacote recebido não é um repositório Git); `miniplayer_exibir_apresentacao` foi mantida, mas `main` não a chama mais (texto desatualizado da M01).
