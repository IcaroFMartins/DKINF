#ifndef RANKING_H
#define RANKING_H

#include <stdbool.h>

#define RANKING_MAX 5
#define RANKING_ARQUIVO "ranking.bin"

typedef struct {
    char nome[20];
    int pontos;
    int fase;
    int tempo;      /* segundos totais de jogo */
} EntradaRanking;

int carregaRanking(EntradaRanking ranking[RANKING_MAX]);
void salvaRanking(const EntradaRanking ranking[RANKING_MAX], int n);
int insereRanking(EntradaRanking ranking[RANKING_MAX], int n,
                  const char *nome, int pontos, int fase, int tempo);
bool pontuacaoEntraNoRanking(const EntradaRanking ranking[RANKING_MAX],
                             int n, int pontos);

#endif /* RANKING_H */
