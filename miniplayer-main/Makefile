CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
$(APP): src/main.c src/miniplayer.c include/miniplayer.h | $(BUILD)
	$(CC) $(CFLAGS) src/main.c src/miniplayer.c -o $@
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha_intercalacao: tests/test_pilha_intercalacao.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_player: tests/test_player.c src/player.c src/pilha.c src/lse.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse_ordenado: tests/test_lse_ordenado.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse_fim: tests/test_lse_fim.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_falha_alocacao: tests/test_falha_alocacao.c src/lse.c src/pilha.c src/fila.c src/player.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -Wl,--wrap=malloc -o $@
TESTES = $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila \
         $(BUILD)/test_pilha_intercalacao $(BUILD)/test_player $(BUILD)/test_lse_fim $(BUILD)/test_lse_ordenado \
         $(BUILD)/test_falha_alocacao
test: $(TESTES)
	@set -e; for t in $(TESTES); do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

# Integracao dos Makefiles incrementais das missoes (acrescentado uma unica vez).
TESTES_MISSOES += test_m02
-include $(wildcard missoes/M*/Makefile.incremental)
.PHONY: test_missoes
test_missoes: $(TESTES_MISSOES)
