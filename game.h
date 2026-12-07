#ifndef GAME_H
#define GAME_H

#include <raylib.h>
#include <stdbool.h>

#define NCOL 31
#define NLIN 31

#define POS 20              /* Tamanho de cada bloco (tile) em pixels */
#define TAM 20
#define HUD_H 40            /* Altura da barra de HUD no topo da janela */
#define SCREEN_W (NCOL * TAM)
#define SCREEN_H (NLIN * TAM + HUD_H)

#define SPEED 0.12f         /* Velocidade horizontal do jogador (tiles/frame) */
#define GRAVITY 0.03f       /* Gravidade (tiles/frame^2) */
#define JUMP_FORCE -0.32f   /* Força do pulo: altura ~1,7 tiles (um só pulo) */
#define ESCADA_VEL 0.10f    /* Velocidade de subida/descida na escada */

#define MAX_BARRIS 8
#define MAX_INIMIGOS 6
#define MAX_MOEDAS 12
#define MAX_MARTELOS 4
#define TOTAL_FASES 3
#define VIDAS_INICIAIS 3
#define TEMPO_FASE 120      /* segundos por fase (fase 3 usa 100, ver main.c) */

/* Estados do jogo (conforme o Guia DKINF):
   0 = menu, 1 = jogando, 2 = pausa, 3 = game over, 4 = vitória */
#define ESTADO_MENU 0
#define ESTADO_JOGANDO 1
#define ESTADO_PAUSA 2
#define ESTADO_GAMEOVER 3
#define ESTADO_VITORIA 4

/* A estrutura mario representa o jogador no jogo, armazenando sua posição
   atual em coordenadas de ponto flutuante (pos, em tiles), as posições
   inteiras dos cantos (intPos), a velocidade vertical (verticalV), o
   número de pulos realizados (jumpCount) e um indicador booleano para
   determinar se o jogador pode pular (canJump).
   Campos novos: viradoEsq (direção do sprite), escalando (na escada),
   noChao, marteloTempo (segundos restantes com o martelo) e
   invencivelTempo (segundos de invencibilidade após perder uma vida). */
typedef struct player {
    float pos[2];
    int intPos[8];
    float verticalV;
    int jumpCount;
    bool canJump;
    bool viradoEsq;
    bool escalando;
    bool noChao;
    float marteloTempo;
    float invencivelTempo;
    float animTempo;
} mario;

/* Barril rolante: posição em tiles, direção horizontal, velocidade
   vertical, se está ativo e se o jogador já ganhou pontos pulando-o. */
typedef struct {
    float row, col;
    float vy;
    int direcao;        /* -1 esquerda, +1 direita */
    bool ativo;
    bool noChao;
    bool contouPulo;
    int ultimaEscadaCol; /* coluna da última escada atravessada (sorteio) */
} Barril;

/* Inimigo em patrulha (chama): anda sobre uma viga e inverte a direção
   nas bordas. */
typedef struct {
    float row, col;
    int direcao;
    bool ativo;
} Inimigo;

/* Coletável: moeda (pontos) ou martelo (poder temporário). */
typedef struct {
    float row, col;
    bool ativo;
    bool ehMartelo;
} Coletavel;

/* Estado completo de uma fase (entidades dinâmicas). */
typedef struct {
    Barril barris[MAX_BARRIS];
    Inimigo inimigos[MAX_INIMIGOS];
    int nInimigos;
    Coletavel coletaveis[MAX_MOEDAS + MAX_MARTELOS];
    int nColetaveis;
    float dkRow, dkCol;     /* posição do gorila (em tiles) */
    float dkAnim;
    float tempoBarril;      /* contador até o próximo barril */
    float intervaloBarril;
    float velBarril;
    int tempoRestante;      /* segundos */
    float tempoAcumulado;
} Fase;

/* Sprites e sons carregados (assets.c). Texturas com carregado=false
   usam o desenho de fallback (retângulos) em render.c. */
typedef struct {
    Texture2D heroiParado, heroiAndando, heroiPulo, heroiEscalada;
    Texture2D gorila, gorilaBraco, princesa, barril, chama;
    Texture2D martelo, moeda, fruta, viga, escada;
    bool carregado;
    Sound somPulo, somMoeda, somMorte, somMartelo, somVitoria;
    Sound somBarril, somClique;
    Music musica;
    bool audioOk;
} Assets;

/* Protótipos (mapa.c, player.c, render.c, entidades.c, assets.c, ranking.c) */
char *alocaMatriz(void);
char *carregaMapa(mario *player, int fase);
void printaMatriz(char *matrix);
void printaMatriz2(char *matrix, const mario player);
bool isSolid(char block);
bool isEscada(char block);
char celula(char *matrix, int row, int col);

void calculaCantosInt(mario *player);
void atualizaJogador(mario *player, char *matrix, Assets *assets);

void drawMatrix(char *matrix, const mario player);
void desenhaFase(char *matrix, const mario *player, const Fase *fase,
                 const Assets *assets);
void desenhaHUD(int pontos, int vidas, int faseNum, int tempo,
                float marteloTempo);
void desenhaSprite(const Assets *assets, Texture2D tex, float col, float row,
                   float larguraTiles, float alturaTiles, bool virar);

void iniciaFase(Fase *fase, char *matrix, int faseNum);
int atualizaFase(Fase *fase, char *matrix, mario *player, int *pontos,
                 int faseNum, Assets *assets);
bool colideEntidade(float r1, float c1, float r2, float c2, float tam);
void tocarSom(Sound som, bool ok);

Assets carregaAssets(void);
void descarregaAssets(Assets *assets);

#endif /* GAME_H */
