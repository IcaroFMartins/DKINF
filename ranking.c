#include <stdio.h>
#include <string.h>
#include "ranking.h"

/* Ranking top 5 em arquivo binário (conforme o Guia DKINF). */

int carregaRanking(EntradaRanking ranking[RANKING_MAX]) {
    FILE *f = fopen(RANKING_ARQUIVO, "rb");
    if (f == NULL) return 0;
    int n = (int)fread(ranking, sizeof(EntradaRanking), RANKING_MAX, f);
    fclose(f);
    if (n < 0) n = 0;
    if (n > RANKING_MAX) n = RANKING_MAX;
    return n;
}

void salvaRanking(const EntradaRanking ranking[RANKING_MAX], int n) {
    FILE *f = fopen(RANKING_ARQUIVO, "wb");
    if (f == NULL) {
        printf("Aviso: não foi possível salvar %s\n", RANKING_ARQUIVO);
        return;
    }
    fwrite(ranking, sizeof(EntradaRanking), (size_t)n, f);
    fclose(f);
}

bool pontuacaoEntraNoRanking(const EntradaRanking ranking[RANKING_MAX],
                             int n, int pontos) {
    if (n < RANKING_MAX) return true;
    return pontos > ranking[n - 1].pontos;
}

int insereRanking(EntradaRanking ranking[RANKING_MAX], int n,
                  const char *nome, int pontos, int fase, int tempo) {
    EntradaRanking nova;
    memset(&nova, 0, sizeof(nova));
    strncpy(nova.nome, nome, sizeof(nova.nome) - 1);
    nova.pontos = pontos;
    nova.fase = fase;
    nova.tempo = tempo;

    int pos = n;
    while (pos > 0 && ranking[pos - 1].pontos < pontos) pos--;
    if (pos >= RANKING_MAX) return n; /* não entra */
    if (n < RANKING_MAX) n++;
    for (int i = n - 1; i > pos; i--) ranking[i] = ranking[i - 1];
    ranking[pos] = nova;
    return n;
}
