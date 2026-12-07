#ifndef RENDER_H
#define RENDER_H

#include "game.h"

void drawMatrix(char* matrix, const mario player);
void desenhaFase(char* matrix, const mario* player, const Fase* fase,
                 const Assets* assets);
void desenhaHUD(int pontos, int vidas, int faseNum, int tempo,
                float marteloTempo);
void desenhaSprite(const Assets* assets, Texture2D tex, float col, float row,
                   float larguraTiles, float alturaTiles, bool virar);

#endif // RENDER_H
