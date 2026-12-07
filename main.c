/*
 * DKINF — Donkey Kong INF (trabalho de fim de semestre, UFRGS)
 *
 * Jogo estilo Donkey Kong clássico (arcade 1981) em C com raylib:
 * subir escadas e vigas, desviar de barris, resgatar a princesa no topo.
 *
 * Estrutura (evolução do código original do Ícaro, sem apagar a base):
 *   main.c      - estados do jogo, menu, pausa, ranking, loop principal
 *   mapa.c      - carregaMapa() (agora lê mapa1/2/3.txt), isSolid/isEscada
 *   player.c    - calculaCantosInt() + atualizaJogador() (pulo único,
 *                 sem strafe no ar, escadas)
 *   render.c    - drawMatrix() original + desenhaFase()/desenhaHUD() com sprites
 *   entidades.c - barris, inimigos em patrulha, coletáveis, gorila
 *   assets.c    - carrega sprites e sons originais de assets/
 *   ranking.c   - top 5 em ranking.bin
 *
 * Correções em relação ao original: o crash ao passar da última fase
 * (carregaMapa(4) retornava NULL e o programa saía com erro) virou
 * vitória; o nome do arquivo de mapa era montado errado e o jogo só
 * tinha mapa.txt; o pulo duplo foi removido.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>
#include "game.h"
#include "mapa.h"
#include "render.h"
#include "player.h"
#include "entidades.h"
#include "assets.h"
#include "ranking.h"

/* Estado extra interno: tela de "fase concluída" entre uma fase e outra. */
#define ESTADO_FASE_OK 5

/* Páginas do menu: 0 principal, 1 como jogar, 2 ranking. */
#define MENU_PRINCIPAL 0
#define MENU_COMO_JOGAR 1
#define MENU_RANKING 2

static void desenhaMenu(int pagina, int selecao,
                        const EntradaRanking *ranking, int nRanking) {
    ClearBackground((Color){16, 16, 28, 255});
    DrawText("DKINF", SCREEN_W / 2 - 110, 60, 80, YELLOW);
    DrawText("Donkey Kong INF", SCREEN_W / 2 - 105, 150, 24,
             (Color){255, 200, 100, 255});
    DrawText("Suba, desvie dos barris e resgate a princesa!",
             SCREEN_W / 2 - 215, 190, 20, WHITE);

    if (pagina == MENU_PRINCIPAL) {
        const char *opcoes[] = {"Novo Jogo", "Como Jogar", "Ranking", "Sair"};
        for (int i = 0; i < 4; i++) {
            int y = 260 + i * 50;
            Color cor = (i == selecao) ? YELLOW : WHITE;
            if (i == selecao)
                DrawRectangle(SCREEN_W / 2 - 130, y - 6, 260, 34,
                              (Color){60, 60, 90, 255});
            DrawText(opcoes[i], SCREEN_W / 2 - 110, y, 24, cor);
        }
        DrawText("Setas/W/S: escolher   Enter/Espaco: confirmar",
                 SCREEN_W / 2 - 205, 500, 18, GRAY);
    } else if (pagina == MENU_COMO_JOGAR) {
        const char *linhas[] = {
            "COMO JOGAR",
            "",
            "A/D ou setas: andar",
            "Espaco: pular (um pulo so, sem virar no ar)",
            "W/S ou setas: subir e descer escadas",
            "P ou Esc: pausar",
            "",
            "Desvie dos barris do gorila e das chamas.",
            "Pule por cima dos barris: +100 pontos.",
            "Pegue o martelo e quebre barris e chamas: +300.",
            "Moedas: +200.",
            "Chegar a princesa: +1000 e bonus de tempo.",
            "Voce tem 3 vidas e um tempo limite por fase.",
            "",
            "Enter: voltar ao menu",
        };
        int nLinhas = (int)(sizeof(linhas) / sizeof(linhas[0]));
        for (int i = 0; i < nLinhas; i++)
            DrawText(linhas[i], 60, 250 + i * 26, i == 0 ? 26 : 20,
                     i == 0 ? YELLOW : WHITE);
    } else {
        DrawText("RANKING - TOP 5", SCREEN_W / 2 - 110, 250, 26, YELLOW);
        if (nRanking == 0) {
            DrawText("Ainda nao ha registros. Jogue e entre para o ranking!",
                     60, 320, 20, WHITE);
        } else {
            for (int i = 0; i < nRanking; i++) {
                DrawText(TextFormat("%d. %-12s  %6d pts   fase %d   %ds",
                                    i + 1, ranking[i].nome, ranking[i].pontos,
                                    ranking[i].fase, ranking[i].tempo),
                         60, 310 + i * 30, 20, WHITE);
            }
        }
        DrawText("Enter: voltar ao menu", SCREEN_W / 2 - 110, 520, 18, GRAY);
    }
}

static void desenhaPausa(int selecao) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 160});
    DrawText("PAUSA", SCREEN_W / 2 - 70, 200, 48, YELLOW);
    const char *opcoes[] = {"Continuar", "Voltar ao Menu", "Sair"};
    for (int i = 0; i < 3; i++) {
        int y = 300 + i * 50;
        Color cor = (i == selecao) ? YELLOW : WHITE;
        if (i == selecao)
            DrawRectangle(SCREEN_W / 2 - 130, y - 6, 260, 34,
                          (Color){60, 60, 90, 255});
        DrawText(opcoes[i], SCREEN_W / 2 - 110, y, 24, cor);
    }
}

int main(void) {
    mario jogador = {0};
    mario *player1 = &jogador;
    int faseAtual = 1;
    int estado = ESTADO_MENU;
    int pontos = 0;
    int vidas = VIDAS_INICIAIS;
    int tempoTotal = 0;
    int paginaMenu = MENU_PRINCIPAL;
    int selecaoMenu = 0;
    int selecaoPausa = 0;

    char *matrix = NULL;
    Fase fase = {0};
    float posInicial[2] = {28, 3};
    float tempoFaseOk = 0;
    int bonusFase = 0;

    EntradaRanking ranking[RANKING_MAX];
    int nRanking = carregaRanking(ranking);

    /* Nome para o ranking (entrada de texto). */
    char nomeJogador[20] = {0};
    int nomeLen = 0;
    bool pedindoNome = false;
    bool nomeSalvo = false;

    InitWindow(SCREEN_W, SCREEN_H, "DKINF - Donkey Kong INF");
    SetTargetFPS(60);
    Assets assets = carregaAssets();

    /* Carrega a fase 1 para o jogo já começar pronto (o menu é
       desenhado por cima até o jogador escolher "Novo Jogo"). */
    matrix = carregaMapa(player1, faseAtual);
    if (matrix == NULL) {
        printf("Erro: mapa1.txt não encontrado. Rode o jogo na pasta do projeto.\n");
        descarregaAssets(&assets);
        CloseWindow();
        return 1;
    }
    posInicial[0] = player1->pos[0];
    posInicial[1] = player1->pos[1];
    iniciaFase(&fase, matrix, faseAtual);
    printaMatriz(matrix);

    while (!WindowShouldClose()) {
        if (assets.audioOk) UpdateMusicStream(assets.musica);

        switch (estado) {
        case ESTADO_MENU: {
            if (paginaMenu == MENU_PRINCIPAL) {
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
                    selecaoMenu = (selecaoMenu + 3) % 4;
                    tocarSom(assets.somClique, assets.audioOk);
                }
                if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
                    selecaoMenu = (selecaoMenu + 1) % 4;
                    tocarSom(assets.somClique, assets.audioOk);
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                    tocarSom(assets.somClique, assets.audioOk);
                    if (selecaoMenu == 0) {
                        /* Novo jogo: zera tudo e recarrega a fase 1. */
                        pontos = 0;
                        vidas = VIDAS_INICIAIS;
                        tempoTotal = 0;
                        faseAtual = 1;
                        nomeSalvo = false;
                        pedindoNome = false;
                        free(matrix);
                        matrix = carregaMapa(player1, faseAtual);
                        if (matrix == NULL) { estado = ESTADO_VITORIA; break; }
                        posInicial[0] = player1->pos[0];
                        posInicial[1] = player1->pos[1];
                        iniciaFase(&fase, matrix, faseAtual);
                        estado = ESTADO_JOGANDO;
                    } else if (selecaoMenu == 1) {
                        paginaMenu = MENU_COMO_JOGAR;
                    } else if (selecaoMenu == 2) {
                        paginaMenu = MENU_RANKING;
                    } else {
                        CloseWindow();
                    }
                }
            } else {
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
                    IsKeyPressed(KEY_ESCAPE))
                    paginaMenu = MENU_PRINCIPAL;
            }
            BeginDrawing();
            desenhaMenu(paginaMenu, selecaoMenu, ranking, nRanking);
            EndDrawing();
            break;
        }

        case ESTADO_JOGANDO: {
            /* Pausa: NÃO dar break aqui. O frame ainda precisa passar
               por Begin/EndDrawing para o raylib atualizar o estado do
               teclado; sem isso, o mesmo toque de P seria lido de novo
               no frame seguinte e o pause desligaria sozinho. */
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                estado = ESTADO_PAUSA;
                selecaoPausa = 0;
            } else {
            atualizaJogador(player1, matrix, &assets);
            int evento = atualizaFase(&fase, matrix, player1, &pontos,
                                      faseAtual, &assets);
            if (evento == EVENTO_MORTE) {
                tocarSom(assets.somMorte, assets.audioOk);
                vidas--;
                tempoTotal += (int)fase.tempoAcumulado;
                if (vidas <= 0) {
                    estado = ESTADO_GAMEOVER;
                    pedindoNome = pontuacaoEntraNoRanking(ranking, nRanking, pontos);
                    nomeLen = 0;
                    nomeJogador[0] = '\0';
                    nomeSalvo = false;
                } else {
                    /* Renascimento: volta ao início da fase, com 2s de
                       invencibilidade; os barris somem, o resto fica. */
                    player1->pos[0] = posInicial[0];
                    player1->pos[1] = posInicial[1];
                    player1->verticalV = 0;
                    player1->escalando = false;
                    player1->marteloTempo = 0;
                    player1->invencivelTempo = 2.0f;
                    for (int i = 0; i < MAX_BARRIS; i++) fase.barris[i].ativo = false;
                    fase.tempoBarril = 1.0f;
                }
            } else if (evento == EVENTO_FASE_OK) {
                bonusFase = 1000 + fase.tempoRestante * 10;
                pontos += bonusFase;
                tempoTotal += (int)fase.tempoAcumulado;
                tocarSom(assets.somVitoria, assets.audioOk);
                tempoFaseOk = 0;
                estado = ESTADO_FASE_OK;
            }
            } /* fim do else (não pausado) */
            BeginDrawing();
            ClearBackground(BLACK);
            desenhaHUD(pontos, vidas, faseAtual, fase.tempoRestante,
                       player1->marteloTempo);
            desenhaFase(matrix, player1, &fase, &assets);
            EndDrawing();
            break;
        }

        case ESTADO_FASE_OK: {
            tempoFaseOk += GetFrameTime();
            BeginDrawing();
            ClearBackground(BLACK);
            desenhaHUD(pontos, vidas, faseAtual, fase.tempoRestante,
                       player1->marteloTempo);
            desenhaFase(matrix, player1, &fase, &assets);
            DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 140});
            DrawText("FASE CONCLUIDA!", SCREEN_W / 2 - 170, 240, 40, YELLOW);
            DrawText(TextFormat("Bonus: +%d pontos", bonusFase),
                     SCREEN_W / 2 - 110, 300, 24, WHITE);
            DrawText(TextFormat("Total: %d pontos", pontos),
                     SCREEN_W / 2 - 100, 340, 24, WHITE);
            EndDrawing();
            if (tempoFaseOk > 2.5f) {
                if (faseAtual >= TOTAL_FASES) {
                    /* Fim do jogo: vitória (antes isso chamava
                       carregaMapa(4), que não existe, e o jogo fechava). */
                    estado = ESTADO_VITORIA;
                    pedindoNome = pontuacaoEntraNoRanking(ranking, nRanking, pontos);
                    nomeLen = 0;
                    nomeJogador[0] = '\0';
                    nomeSalvo = false;
                } else {
                    faseAtual++;
                    free(matrix);
                    matrix = carregaMapa(player1, faseAtual);
                    if (matrix == NULL) {
                        estado = ESTADO_VITORIA;
                        pedindoNome = pontuacaoEntraNoRanking(ranking, nRanking, pontos);
                        nomeLen = 0;
                        nomeJogador[0] = '\0';
                        nomeSalvo = false;
                        break;
                    }
                    posInicial[0] = player1->pos[0];
                    posInicial[1] = player1->pos[1];
                    iniciaFase(&fase, matrix, faseAtual);
                    estado = ESTADO_JOGANDO;
                }
            }
            break;
        }

        case ESTADO_PAUSA: {
            if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))
                selecaoPausa = (selecaoPausa + 2) % 3;
            if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))
                selecaoPausa = (selecaoPausa + 1) % 3;
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                if (selecaoPausa == 0) estado = ESTADO_JOGANDO;
                else if (selecaoPausa == 1) {
                    estado = ESTADO_MENU;
                    paginaMenu = MENU_PRINCIPAL;
                } else CloseWindow();
            }
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE))
                estado = ESTADO_JOGANDO;
            BeginDrawing();
            ClearBackground(BLACK);
            desenhaHUD(pontos, vidas, faseAtual, fase.tempoRestante,
                       player1->marteloTempo);
            desenhaFase(matrix, player1, &fase, &assets);
            desenhaPausa(selecaoPausa);
            EndDrawing();
            break;
        }

        case ESTADO_GAMEOVER:
        case ESTADO_VITORIA: {
            bool vitoria = (estado == ESTADO_VITORIA);
            if (pedindoNome && !nomeSalvo) {
                int tecla = GetCharPressed();
                while (tecla > 0) {
                    if (tecla >= 32 && tecla < 127 && nomeLen < 12) {
                        nomeJogador[nomeLen++] = (char)tecla;
                        nomeJogador[nomeLen] = '\0';
                    }
                    tecla = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && nomeLen > 0) {
                    nomeJogador[--nomeLen] = '\0';
                }
                if (IsKeyPressed(KEY_ENTER)) {
                    if (nomeLen == 0) {
                        strcpy(nomeJogador, "JOGADOR");
                        nomeLen = 7;
                    }
                    nRanking = insereRanking(ranking, nRanking, nomeJogador,
                                             pontos, faseAtual, tempoTotal);
                    salvaRanking(ranking, nRanking);
                    nomeSalvo = true;
                    pedindoNome = false;
                }
            } else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                estado = ESTADO_MENU;
                paginaMenu = MENU_PRINCIPAL;
                nRanking = carregaRanking(ranking);
            }
            BeginDrawing();
            ClearBackground((Color){16, 16, 28, 255});
            if (vitoria) {
                DrawText("VITORIA!", SCREEN_W / 2 - 110, 120, 60, YELLOW);
                DrawText("Voce resgatou a princesa nas 3 fases!",
                         SCREEN_W / 2 - 210, 200, 20, WHITE);
            } else {
                DrawText("GAME OVER", SCREEN_W / 2 - 140, 120, 60, RED);
                DrawText("Suas vidas acabaram. Tente de novo!",
                         SCREEN_W / 2 - 190, 200, 20, WHITE);
            }
            DrawText(TextFormat("Pontos: %d    Fase: %d    Tempo: %ds",
                                pontos, faseAtual, tempoTotal),
                     SCREEN_W / 2 - 170, 250, 20, WHITE);
            if (pedindoNome && !nomeSalvo) {
                DrawText("Novo recorde! Digite seu nome:",
                         SCREEN_W / 2 - 160, 320, 22, YELLOW);
                DrawText(TextFormat("%s_", nomeJogador),
                         SCREEN_W / 2 - 100, 360, 28, WHITE);
                DrawText("Enter: salvar", SCREEN_W / 2 - 70, 410, 18, GRAY);
            } else {
                DrawText("TOP 5", SCREEN_W / 2 - 40, 320, 24, YELLOW);
                for (int i = 0; i < nRanking; i++) {
                    DrawText(TextFormat("%d. %-12s  %6d pts   fase %d",
                                        i + 1, ranking[i].nome, ranking[i].pontos,
                                        ranking[i].fase),
                             90, 360 + i * 28, 20, WHITE);
                }
                DrawText("Enter: voltar ao menu", SCREEN_W / 2 - 110, 540, 18, GRAY);
            }
            EndDrawing();
            break;
        }
        }
    }

    free(matrix);
    descarregaAssets(&assets);
    CloseWindow();
    return 0;
}
