#ifndef ENTIDADES_H
#define ENTIDADES_H

#include "game.h"

/* Retorno de atualizaFase(): 0 = nada, 1 = jogador morreu, 2 = fase completa. */
#define EVENTO_NADA 0
#define EVENTO_MORTE 1
#define EVENTO_FASE_OK 2

void iniciaFase(Fase *fase, char *matrix, int faseNum);
int atualizaFase(Fase *fase, char *matrix, mario *player, int *pontos,
                 int faseNum, Assets *assets);
bool colideEntidade(float r1, float c1, float r2, float c2, float tam);

#endif /* ENTIDADES_H */
