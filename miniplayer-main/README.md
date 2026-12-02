# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Compilação
`make` e `./build/miniplayer`.

## Testes
`make test`. **ATENÇÃO:** os testes estão preparados para falhar até que os stubs sejam implementados. Isso é intencional. Comece com `make build/test_musica && ./build/test_musica`.

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.

## Estado atual (02/12/2026)
| Missão | Conteúdo | Situação |
|---|---|---|
| M01 | `musica_criar` / `musica_destruir` | Concluída |
| M02 | LSE: criar, tamanho, primeiro | Concluída |
| M03 | LSE: inserir no início, percorrer, destruir | Concluída |
| M04 | LSE: inserir no fim, buscar, remover, remover início | Concluída |
| M05 | LSE: inserção ordenada genérica e estável | Concluída |
| M06 | Pilha por composição | Concluída |
| M07 | `player` (histórico e avanço com duas pilhas) | Concluída |
| M08 | Fila por composição + ponteiro `fim` na LSE (enfileirar O(1)) | Concluída |
| M09–M12 | Integração, arquivos, testes finais, apresentação | Pendentes (`miniplayer.c` ainda é só a tela de apresentação) |

### Como executar
```bash
make                  # compila ./build/miniplayer
make test             # testes da raiz (tests/), incluindo os testes próprios
make test_missoes     # testes das missões M02 a M08
make test_m08         # uma missão específica (test_m03, test_m04, ...)
```
Os Makefiles das missões (`missoes/M*/Makefile.incremental`) são incluídos pelo `Makefile` principal.

### Módulos novos
`include/player.h` e `src/player.c` (M07). Testes próprios: `tests/test_pilha_intercalacao.c`, `tests/test_player.c`, `tests/test_lse_fim.c`, `tests/test_falha_alocacao.c` e `tests/test_lse_ordenado.c`.
