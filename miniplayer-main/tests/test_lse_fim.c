/* Teste proprio da dupla (M08): sequencias mistas de operacoes da LSE comparadas
 * com um modelo em vetor. Detecta erros no ponteiro fim (via inserir_fim apos
 * remocoes) sem acessar a representacao interna. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"

#define MAX 64

static int pool[MAX * 4];
static int *modelo[MAX];
static int n_modelo;
static int visitas;

static int cmp(const void *carga, const void *chave) {
    int a = *(const int *)carga, b = *(const int *)chave;
    return (a > b) - (a < b);
}
static void verificar(void *carga) {
    assert(visitas < n_modelo);
    assert(carga == modelo[visitas]);
    visitas++;
}
static void conferir(const t_lse *l) {
    assert(lse_tamanho(l) == n_modelo);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n_modelo);
    assert(lse_primeiro(l) == (n_modelo ? modelo[0] : NULL));
}
static void modelo_remover(int pos) {
    memmove(&modelo[pos], &modelo[pos + 1], (size_t)(n_modelo - pos - 1) * sizeof *modelo);
    n_modelo--;
}

int main(void) {
    t_lse *l = lse_criar();
    assert(l);
    unsigned semente = 12345u;
    int proximo = 0;

    for (int passo = 0; passo < 2000; passo++) {
        semente = semente * 1103515245u + 12345u;
        int op = (int)((semente >> 16) % 5);
        if (n_modelo >= MAX - 1 && op != 3 && op != 4) op = 3;

        if (op == 0) {                       /* inserir_inicio */
            int *x = &pool[proximo++ % (MAX * 4)];
            *x = (int)((semente >> 8) % 20);
            assert(lse_inserir_inicio(l, x) == 1);
            memmove(&modelo[1], &modelo[0], (size_t)n_modelo * sizeof *modelo);
            modelo[0] = x; n_modelo++;
        } else if (op == 1) {                /* inserir_fim */
            int *x = &pool[proximo++ % (MAX * 4)];
            *x = (int)((semente >> 8) % 20);
            assert(lse_inserir_fim(l, x) == 1);
            modelo[n_modelo++] = x;
        } else if (op == 2) {                /* remover por chave (primeira ocorrencia) */
            int chave = (int)((semente >> 8) % 20);
            int pos = -1;
            for (int i = 0; i < n_modelo; i++) if (*modelo[i] == chave) { pos = i; break; }
            void *r = lse_remover(l, &chave, cmp);
            if (pos < 0) assert(r == NULL);
            else { assert(r == modelo[pos]); modelo_remover(pos); }
        } else if (op == 3) {                /* remover_inicio */
            void *r = lse_remover_inicio(l);
            if (n_modelo == 0) assert(r == NULL);
            else { assert(r == modelo[0]); modelo_remover(0); }
        } else {                             /* buscar nao altera a lista */
            int chave = (int)((semente >> 8) % 20);
            void *r = lse_buscar(l, &chave, cmp);
            int pos = -1;
            for (int i = 0; i < n_modelo; i++) if (*modelo[i] == chave) { pos = i; break; }
            assert(r == (pos < 0 ? NULL : modelo[pos]));
        }
        conferir(l);
    }

    /* Esvazia tudo e confirma que inserir_fim funciona depois de zerar a lista. */
    while (n_modelo > 0) { assert(lse_remover_inicio(l) == modelo[0]); modelo_remover(0); }
    conferir(l);
    int z = 7, w = 8;
    assert(lse_inserir_fim(l, &z) == 1 && lse_inserir_fim(l, &w) == 1);
    modelo[0] = &z; modelo[1] = &w; n_modelo = 2;
    conferir(l);

    lse_destruir(l, NULL);
    puts("test_lse_fim: OK");
    return 0;
}
