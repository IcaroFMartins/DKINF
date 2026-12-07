#include "player.h"
#include "mapa.h"
/** A função calculaCantosInt é responsável por calcular as posições inteiras dos cantos do jogador com base em sua posição atual.
 *  Ela armazena essas posições em um array intPos dentro da estrutura mario, que pode ser usado para verificar colisões ou interações com o ambiente do jogo.
 */
void calculaCantosInt(mario* player) {
    player->intPos[0] = (int) player->pos[0];
    player->intPos[1] = (int) player->pos[1];

  // As próximas linhas calculam as posições inteiras dos cantos do jogador, considerando que o jogador ocupa um espaço de 2x2 blocos no mapa.
    player->intPos[2] = (int) player->pos[0];
    player->intPos[3] = (int) (player->pos[1] + 1);

    player->intPos[4] = (int) (player->pos[0] + 1);
    player->intPos[5] = (int) player->pos[1];

    player->intPos[6] = (int) (player->pos[0] + 1);
    player->intPos[7] = (int) (player->pos[1] + 1);
}

/* Verifica se alguma célula ocupada pelo corpo do jogador (linhas
   pos[0] e pos[0]+0.9, coluna central) é escada. */
static bool sobreEscada(char* matrix, const mario* player) {
    int col = (int)(player->pos[1] + 0.5f);
    int rTopo = (int)(player->pos[0] + 0.1f);
    int rBase = (int)(player->pos[0] + 0.9f);
    return isEscada(celula(matrix, rTopo, col)) ||
           isEscada(celula(matrix, rBase, col));
}

/* Verifica se há escada logo abaixo dos pés (para começar a descer). */
static bool escadaAbaixo(char* matrix, const mario* player) {
    int col = (int)(player->pos[1] + 0.5f);
    int rAbaixo = (int)(player->pos[0] + 1.0f);
    return isEscada(celula(matrix, rAbaixo, col));
}

/* Atualiza o jogador: movimento, gravidade, pulo e escadas.
   Regras do clássico (documentadas no README):
   - Um só pulo, sem pulo duplo.
   - Sem controle horizontal no ar (sem "strafe"): no ar, o jogador
     mantém a direção do pulo; A/D só funcionam no chão ou na escada. */
void atualizaJogador(mario* player, char* matrix, Assets* assets) {
    bool querSubir = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
    bool querDescer = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);

    /* === Entrada/saída da escada === */
    if (!player->escalando) {
        if ((querSubir && sobreEscada(matrix, player)) ||
            (querDescer && (sobreEscada(matrix, player) || escadaAbaixo(matrix, player)))) {
            player->escalando = true;
            player->verticalV = 0;
            /* Alinha o jogador à coluna da escada. */
            int col = (int)(player->pos[1] + 0.5f);
            if (!isEscada(celula(matrix, (int)(player->pos[0] + 0.5f), col)))
                col = (int)(player->pos[1] + 0.5f);
            player->pos[1] = (float)col;
        }
    }

    if (player->escalando) {
        int col = (int)(player->pos[1] + 0.5f);
        if (querSubir) player->pos[0] -= ESCADA_VEL;
        if (querDescer) player->pos[0] += ESCADA_VEL;
        player->pos[1] = (float)col;
        player->animTempo += GetFrameTime();

        /* Saiu por cima: chegou à viga acima da escada. A viga está na
           linha (topo da escada - 1); ao alcançá-la, sobe nela. */
        int rTopo = (int)(player->pos[0] + 0.1f);
        if (querSubir && isSolid(celula(matrix, rTopo, col)) &&
            !isEscada(celula(matrix, rTopo, col))) {
            player->pos[0] = (float)(rTopo - 1);
            player->escalando = false;
            player->noChao = true;
            player->verticalV = 0;
        }
        /* Saiu por baixo: os pés chegaram à viga abaixo da escada. */
        int rPe = (int)(player->pos[0] + 1.0f);
        if (querDescer && isSolid(celula(matrix, rPe, col)) &&
            !isEscada(celula(matrix, rPe, col))) {
            player->pos[0] = (float)(rPe - 1);
            player->escalando = false;
            player->noChao = true;
            player->verticalV = 0;
        }
        /* Perdeu a escada (ex.: andou para fora dela): volta a cair. */
        if (player->escalando && !sobreEscada(matrix, player) &&
            !escadaAbaixo(matrix, player) && player->noChao) {
            player->escalando = false;
        }
        if (player->marteloTempo > 0) player->marteloTempo -= GetFrameTime();
        if (player->invencivelTempo > 0) player->invencivelTempo -= GetFrameTime();
        return;
    }

    /* === 1. MOVIMENTAÇÃO HORIZONTAL (só no chão: sem strafe no ar) === */
    if (player->noChao) {
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
            player->pos[1] += SPEED;
            player->viradoEsq = false;
            player->animTempo += GetFrameTime();
        }
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
            player->pos[1] -= SPEED;
            player->viradoEsq = true;
            player->animTempo += GetFrameTime();
        }
    }

    /* === 2. COLISÃO HORIZONTAL === */
    calculaCantosInt(player);
    int rowTop = (int)(player->pos[0] + 0.1f);
    int rowBottom = (int)(player->pos[0] + 0.9f);

    if (isSolid(celula(matrix, rowTop, (int)(player->pos[1] + 1.0f))) ||
        isSolid(celula(matrix, rowBottom, (int)(player->pos[1] + 1.0f)))) {
        player->pos[1] = (float)((int)(player->pos[1] + 1.0f) - 1.0f);
    }
    if (isSolid(celula(matrix, rowTop, (int)(player->pos[1]))) ||
        isSolid(celula(matrix, rowBottom, (int)(player->pos[1])))) {
        player->pos[1] = (float)((int)(player->pos[1]) + 1.0f);
    }
    if (player->pos[1] < 1.0f) player->pos[1] = 1.0f;
    if (player->pos[1] > (float)(NCOL - 2)) player->pos[1] = (float)(NCOL - 2);

    /* === 3. FÍSICA VERTICAL (gravidade e pulo) === */
    player->verticalV += GRAVITY;
    player->pos[0] += player->verticalV;
    calculaCantosInt(player);

    player->noChao = false;
    if (player->verticalV >= 0) {
        if (isSolid(celula(matrix, player->intPos[4], player->intPos[5])) ||
            isSolid(celula(matrix, player->intPos[6], player->intPos[7]))) {
            player->pos[0] = (float)player->intPos[0];
            player->verticalV = 0;
            player->noChao = true;
            player->jumpCount = 0;
        }
    }
    if (player->verticalV < 0) {
        if (isSolid(celula(matrix, player->intPos[0], player->intPos[1])) ||
            isSolid(celula(matrix, player->intPos[2], player->intPos[3]))) {
            player->pos[0] = (float)(player->intPos[0] + 1);
            player->verticalV = 0;
        }
    }
    if (player->pos[0] < 0) { player->pos[0] = 0; player->verticalV = 0; }

    /* === 4. PULO: um só, a partir do chão (o pulo duplo original foi
           removido por não existir no clássico). Espaço ou W pulam;
           W também é usado para subir escadas (a escada tem prioridade,
           tratada acima). */
    if ((IsKeyPressed(KEY_SPACE)) && player->noChao && !player->escalando) {
        player->verticalV = JUMP_FORCE;
        player->jumpCount = 1;
        player->noChao = false;
        tocarSom(assets->somPulo, assets->audioOk);
    }

    if (player->marteloTempo > 0) player->marteloTempo -= GetFrameTime();
    if (player->invencivelTempo > 0) player->invencivelTempo -= GetFrameTime();
}
