#include <stdlib.h>
#include <string.h>
#include "entidades.h"
#include "mapa.h"
#include "assets.h"

/* Vigas do mapa (linhas das plataformas), na ordem de cima para baixo. */
static const int VIGAS[] = {4, 9, 14, 19, 24, 29};
static const int N_VIGAS = 6;

bool colideEntidade(float r1, float c1, float r2, float c2, float tam) {
    float dr = r1 - r2;
    float dc = c1 - c2;
    if (dr < 0) dr = -dr;
    if (dc < 0) dc = -dc;
    return (dr < tam && dc < tam);
}

static int indiceViga(int linhaPlataforma) {
    for (int i = 0; i < N_VIGAS; i++)
        if (VIGAS[i] == linhaPlataforma) return i;
    return 0;
}

void iniciaFase(Fase *fase, char *matrix, int faseNum) {
    memset(fase, 0, sizeof(*fase));
    fase->dkRow = 2;
    fase->dkCol = 3;
    fase->intervaloBarril = (faseNum == 1) ? 3.0f : (faseNum == 2) ? 2.2f : 1.6f;
    fase->velBarril = (faseNum == 1) ? 0.055f : (faseNum == 2) ? 0.07f : 0.085f;
    fase->tempoRestante = (faseNum == 3) ? 100 : TEMPO_FASE;
    fase->tempoBarril = 1.0f; /* primeiro barril sai 1s após a fase começar */
    for (int i = 0; i < MAX_BARRIS; i++) fase->barris[i].ultimaEscadaCol = -1;

    /* Varre o mapa e transforma os marcadores em entidades. */
    for (int r = 0; r < NLIN; r++) {
        for (int c = 0; c < NCOL; c++) {
            char ch = matrix[r * NCOL + c];
            if (ch == 'K') {
                fase->dkRow = (float)r;
                fase->dkCol = (float)c;
            } else if (ch == 'E' && fase->nInimigos < MAX_INIMIGOS) {
                Inimigo *e = &fase->inimigos[fase->nInimigos++];
                e->row = (float)r;
                e->col = (float)c;
                e->direcao = (fase->nInimigos % 2) ? 1 : -1;
                e->ativo = true;
            } else if (ch == 'C' && fase->nColetaveis < MAX_MOEDAS + MAX_MARTELOS) {
                Coletavel *co = &fase->coletaveis[fase->nColetaveis++];
                co->row = (float)r;
                co->col = (float)c;
                co->ativo = true;
                co->ehMartelo = false;
            } else if (ch == 'M' && fase->nColetaveis < MAX_MOEDAS + MAX_MARTELOS) {
                Coletavel *co = &fase->coletaveis[fase->nColetaveis++];
                co->row = (float)r;
                co->col = (float)c;
                co->ativo = true;
                co->ehMartelo = true;
            }
        }
    }
}

static void geraBarril(Fase *fase) {
    for (int i = 0; i < MAX_BARRIS; i++) {
        if (fase->barris[i].ativo) continue;
        Barril *b = &fase->barris[i];
        b->row = fase->dkRow + 0.5f;
        b->col = fase->dkCol + 1.0f;
        b->vy = 0;
        b->direcao = 1;
        b->ativo = true;
        b->noChao = false;
        b->contouPulo = false;
        b->ultimaEscadaCol = -1;
        return;
    }
}

static void atualizaBarril(Fase *fase, Barril *b, char *matrix, Assets *assets) {
    int colCentro = (int)(b->col + 0.5f);
    int rowInt = (int)(b->row + 0.5f);

    if (b->noChao) {
        b->col += b->direcao * fase->velBarril;
        colCentro = (int)(b->col + 0.5f);

        /* Parede à frente: o barril cai pela borda da viga. Desce um
           pouco além da viga atual para não aterrissar nela de novo. */
        if (isSolid(celula(matrix, rowInt, colCentro + b->direcao))) {
            b->noChao = false;
            b->vy = 0.05f;
            b->row += 1.1f;
            return;
        }
        /* Fim da viga à frente: cai para a viga de baixo. */
        if (!isSolid(celula(matrix, rowInt + 1, colCentro + b->direcao))) {
            b->noChao = false;
            b->vy = 0.02f;
            return;
        }
        /* Às vezes desce pela escada (sorteio ao cruzar o topo dela). */
        if (celula(matrix, rowInt + 2, colCentro) == 'D' &&
            b->ultimaEscadaCol != colCentro) {
            b->ultimaEscadaCol = colCentro;
            if (GetRandomValue(0, 99) < 30) {
                b->noChao = false;
                b->vy = 0.05f;
                return;
            }
        }
    } else {
        b->vy += GRAVITY;
        b->row += b->vy;
        /* Aterrissou numa viga? */
        if (b->vy >= 0) {
            int abaixo = (int)(b->row + 1.0f);
            if (isSolid(celula(matrix, abaixo, colCentro))) {
                b->row = (float)(abaixo - 1);
                b->vy = 0;
                b->noChao = true;
                /* Direção em zigue-zague: cada viga rola para um lado. */
                int idx = indiceViga(abaixo);
                b->direcao = (idx % 2 == 0) ? 1 : -1;
                tocarSom(assets->somBarril, assets->audioOk);
            }
        }
        if (b->row > NLIN - 2) b->ativo = false;
    }

    /* No chão, encostou na parede lateral: some (não cai para sempre). */
    if (b->noChao && (int)(b->row) >= NLIN - 3) {
        if (colCentro <= 1 || colCentro >= NCOL - 2) b->ativo = false;
    }
}

int atualizaFase(Fase *fase, char *matrix, mario *player, int *pontos,
                 int faseNum, Assets *assets) {
    float dt = GetFrameTime();

    /* Cronômetro da fase. */
    fase->tempoAcumulado += dt;
    int decorrido = (int)fase->tempoAcumulado;
    int limite = (faseNum == 3) ? 100 : TEMPO_FASE;
    fase->tempoRestante = limite - decorrido;
    if (fase->tempoRestante <= 0) return EVENTO_MORTE;

    /* Animação do gorila (braço levantado ao jogar o barril). */
    if (fase->dkAnim > 0) fase->dkAnim -= dt;

    /* Modo de teste (DKINF_MODO_TESTE=1): sem barris nem inimigos, só
       para depuração e testes — ver README. */
    bool modoTeste = getenv("DKINF_MODO_TESTE") != NULL;
    if (modoTeste) fase->tempoBarril = 9999.0f;
    fase->tempoBarril -= dt;
    if (fase->tempoBarril <= 0) {
        geraBarril(fase);
        fase->tempoBarril = fase->intervaloBarril;
        fase->dkAnim = 0.5f;
    }

    /* Barris. */
    for (int i = 0; i < MAX_BARRIS; i++) {
        Barril *b = &fase->barris[i];
        if (!b->ativo) continue;
        atualizaBarril(fase, b, matrix, assets);

        /* Pontos por pular por cima do barril. */
        if (!b->contouPulo && !player->noChao && !player->escalando &&
            (b->row - player->pos[0]) > 0.3f &&
            (b->row - player->pos[0]) < 2.0f) {
            float dc = b->col - player->pos[1];
            if (dc < 0) dc = -dc;
            if (dc < 0.6f) {
                b->contouPulo = true;
                *pontos += 100;
                tocarSom(assets->somMoeda, assets->audioOk);
            }
        }

        /* Colisão com o jogador. */
        if (colideEntidade(player->pos[0], player->pos[1], b->row, b->col, 0.8f)) {
            if (player->marteloTempo > 0) {
                b->ativo = false;
                *pontos += 300;
                tocarSom(assets->somMartelo, assets->audioOk);
            } else if (player->invencivelTempo <= 0) {
                return EVENTO_MORTE;
            }
        }
    }

    /* Inimigos em patrulha (parados e inofensivos no modo de teste). */
    if (modoTeste) goto pulaInimigos;
    for (int i = 0; i < fase->nInimigos; i++) {
        Inimigo *e = &fase->inimigos[i];
        if (!e->ativo) continue;
        e->col += e->direcao * 0.05f;
        int colCentro = (int)(e->col + 0.5f);
        int rowInt = (int)e->row;
        bool parede = isSolid(celula(matrix, rowInt, colCentro + e->direcao));
        bool semChao = !isSolid(celula(matrix, rowInt + 1, colCentro + e->direcao));
        if (parede || semChao) {
            e->direcao *= -1;
            e->col += e->direcao * 0.05f;
        }
        if (colideEntidade(player->pos[0], player->pos[1], e->row, e->col, 0.8f)) {
            if (player->marteloTempo > 0) {
                e->ativo = false;
                *pontos += 300;
                tocarSom(assets->somMartelo, assets->audioOk);
            } else if (player->invencivelTempo <= 0) {
                return EVENTO_MORTE;
            }
        }
    }

pulaInimigos:
    /* Coletáveis. */
    for (int i = 0; i < fase->nColetaveis; i++) {
        Coletavel *c = &fase->coletaveis[i];
        if (!c->ativo) continue;
        if (colideEntidade(player->pos[0], player->pos[1], c->row, c->col, 0.8f)) {
            c->ativo = false;
            if (c->ehMartelo) {
                player->marteloTempo = 8.0f;
                tocarSom(assets->somMartelo, assets->audioOk);
            } else {
                *pontos += 200;
                tocarSom(assets->somMoeda, assets->audioOk);
            }
        }
    }

    /* Chegou à princesa (porta F)? */
    int pr = (int)(player->pos[0] + 0.5f);
    int pc = (int)(player->pos[1] + 0.5f);
    if (celula(matrix, pr, pc) == 'F') return EVENTO_FASE_OK;

    return EVENTO_NADA;
}
