#include <raylib.h>
#include "render.h"

/* Desenha uma textura na posição (col, row) em tiles, com o tamanho dado
   em tiles. Se a textura não foi carregada, desenha um retângulo colorido
   (fallback, para o jogo nunca ficar sem visual). */
void desenhaSprite(const Assets* assets, Texture2D tex, float col, float row,
                   float larguraTiles, float alturaTiles, bool virar) {
    float x = col * POS;
    float y = HUD_H + row * POS;
    float w = larguraTiles * TAM;
    float h = alturaTiles * TAM;
    if (assets->carregado && tex.id != 0) {
        Rectangle src = {0, 0, (float)tex.width, (float)tex.height};
        if (virar) src.width = -src.width;
        Rectangle dst = {x, y, w, h};
        DrawTexturePro(tex, src, dst, (Vector2){0, 0}, 0.0f, WHITE);
    } else {
        DrawRectangle((int)x, (int)y, (int)w, (int)h, MAGENTA);
    }
}

/* Desenha o mapa e o jogador (versão original, mantida por
   compatibilidade): agora usa sprites quando disponíveis. */
void drawMatrix(char* matrix, const mario player) {
    for (int i = 0; i < NLIN; i++) {
        for (int j = 0; j < NCOL; j++) {
            char c = matrix[i * NCOL + j];
            switch (c) {
                case 'F':
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM, PINK);
                    break;
                case 'Z':
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM, BLUE);
                    break;
                case 'S':
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM, GREEN);
                    break;
                case 'H':
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM, YELLOW);
                    break;
                case 'D':
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM, ORANGE);
                    break;
                default:
                    break;
            }
        }
    }
    DrawRectangle((int)(player.pos[1] * POS), HUD_H + (int)(player.pos[0] * POS),
                  TAM, TAM, RED);
}

/* Desenha a fase completa com sprites: vigas, escadas, princesa, gorila,
   barris, inimigos, coletáveis e o jogador. */
void desenhaFase(char* matrix, const mario* player, const Fase* fase,
                 const Assets* assets) {
    /* Cenário estático */
    for (int i = 0; i < NLIN; i++) {
        for (int j = 0; j < NCOL; j++) {
            char c = matrix[i * NCOL + j];
            if (c == 'Z') {
                if (assets->carregado)
                    desenhaSprite(assets, assets->viga, (float)j, (float)i, 1, 1, false);
                else
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM,
                                  (Color){178, 80, 40, 255});
            } else if (c == 'S' || c == 'H' || c == 'D') {
                if (assets->carregado)
                    desenhaSprite(assets, assets->escada, (float)j, (float)i, 1, 1, false);
                else
                    DrawRectangle(j * POS, HUD_H + i * POS, TAM, TAM,
                                  (Color){150, 100, 60, 255});
            } else if (c == 'F') {
                desenhaSprite(assets, assets->princesa, (float)j, (float)i, 1, 1, false);
            }
        }
    }

    /* Gorila no topo (2x2 tiles, ancorado em dkRow/dkCol). */
    Texture2D dkTex = (fase->dkAnim < 0.5f) ? assets->gorila : assets->gorilaBraco;
    desenhaSprite(assets, dkTex, fase->dkCol, fase->dkRow, 2, 2, false);

    /* Coletáveis (moedas e martelos). */
    for (int i = 0; i < fase->nColetaveis; i++) {
        Coletavel c = fase->coletaveis[i];
        if (!c.ativo) continue;
        if (c.ehMartelo)
            desenhaSprite(assets, assets->martelo, c.col, c.row, 1, 1, false);
        else
            desenhaSprite(assets, assets->moeda, c.col, c.row, 1, 1, false);
    }

    /* Inimigos em patrulha. */
    for (int i = 0; i < fase->nInimigos; i++) {
        Inimigo e = fase->inimigos[i];
        if (!e.ativo) continue;
        desenhaSprite(assets, e.direcao < 0 ? assets->chama : assets->chama,
                      e.col, e.row, 1, 1, false);
    }

    /* Barris. */
    for (int i = 0; i < MAX_BARRIS; i++) {
        Barril b = fase->barris[i];
        if (!b.ativo) continue;
        desenhaSprite(assets, assets->barril, b.col, b.row, 1, 1, false);
    }

    /* Jogador: sprite conforme o estado; pisca durante invencibilidade. */
    if (player->invencivelTempo <= 0 ||
        ((int)(player->invencivelTempo * 10) % 2) == 0) {
        Texture2D tex = assets->heroiParado;
        if (player->escalando) tex = assets->heroiEscalada;
        else if (!player->noChao) tex = assets->heroiPulo;
        else if (player->animTempo > 0.01f &&
                 ((int)(player->animTempo * 8) % 2) == 1)
            tex = assets->heroiAndando;
        desenhaSprite(assets, tex, player->pos[1], player->pos[0], 1, 1,
                      player->viradoEsq);
        /* Martelo na mão: desenha o martelo ao lado do jogador. */
        if (player->marteloTempo > 0)
            desenhaSprite(assets, assets->martelo,
                          player->pos[1] + (player->viradoEsq ? -0.6f : 0.6f),
                          player->pos[0], 1, 1, false);
    }
}

void desenhaHUD(int pontos, int vidas, int faseNum, int tempo,
                float marteloTempo) {
    DrawRectangle(0, 0, SCREEN_W, HUD_H, (Color){20, 20, 30, 255});
    DrawText(TextFormat("PONTOS %06d", pontos), 10, 11, 18, YELLOW);
    DrawText(TextFormat("VIDAS %d", vidas), 165, 11, 18, RED);
    DrawText(TextFormat("FASE %d/%d", faseNum, TOTAL_FASES), 265, 11, 18, WHITE);
    DrawText(TextFormat("TEMPO %d", tempo), 375, 11, 18, WHITE);
    if (marteloTempo > 0)
        DrawText(TextFormat("MARTELO %.0f", marteloTempo), 505, 12, 16, ORANGE);
}
