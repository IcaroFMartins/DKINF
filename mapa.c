#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"
#include <string.h>

char* alocaMatriz(void) {
    // Aloca memória para armazenar o mapa como uma matriz unidimensional
    return (char*) malloc(sizeof(char) * NCOL * NLIN);
}

/* Lê a célula (row, col) com segurança: fora dos limites, devolve 'Z'
   (parede), para nenhuma entidade sair do mapa. */
char celula(char* matrix, int row, int col) {
    if (matrix == NULL) return 'Z';
    if (row < 0 || row >= NLIN || col < 0 || col >= NCOL) return 'Z';
    return matrix[row * NCOL + col];
}

char* carregaMapa(mario* player, int fase) {
    // Variável temporária para cada caractere lido do arquivo
    char tmpChar;

    // Aloca a matriz do mapa na memória
    char* matrix = alocaMatriz();
    if (matrix == NULL) return NULL;

    // Inicializa a matriz com espaços em branco
    for (int i = 0; i < NCOL * NLIN; i++) {
        matrix[i] = ' ';
    }

    /* Nome do arquivo: mapa<fase>.txt (antes o código montava o nome
       caractere a caractere e o arquivo se chamava mapa.txt, então
       carregar a fase 1 já falhava; o crash ao passar da última fase
       vinha daqui: mapa4.txt não existe e o main.c original tratava
       NULL como erro fatal). */
    char mapaNome[32];
    snprintf(mapaNome, sizeof(mapaNome), "mapa%d.txt", fase);

    // Abre o arquivo de mapa para leitura
    FILE* maps = fopen(mapaNome, "r");
    if (maps == NULL) {
        printf("Error: Could not open file %s.\n", mapaNome);
        free(matrix); // Libera memória se o arquivo não puder ser aberto
        return NULL;
    }

    int row = 0, col = 0; // Contadores de linha e coluna do mapa

    // Lê o arquivo caractere a caractere até o fim do arquivo ou até preencher todas as linhas
    while ((tmpChar = (char) fgetc(maps)) != EOF && row < NLIN) {
        // Ignora quebras de linha e retornos de carro
        if (tmpChar == '\n' || tmpChar == '\r') {
            if (col > 0) {
                row++; // Avança para a próxima linha
                col = 0; // Reinicia a coluna
            }
            continue;
        }

        // Apenas processa caracteres dentro do limite de colunas definido
        if (col < NCOL) {
            int idx = row * NCOL + col; // Converte coordenada 2D para índice 1D

            if (tmpChar == 'P') {
                // Registra a posição inicial do jogador
                player->pos[0] = (float) row;
                player->pos[1] = (float) col;
                matrix[idx] = ' '; // Substitui 'P' por espaço no mapa
            } else {
                /* 'K' (gorila), 'E' (inimigo), 'C' (moeda), 'M' (martelo)
                   e 'F' (princesa) ficam na matriz: iniciaFase() os lê
                   e transforma em entidades; o desenho usa os sprites. */
                matrix[idx] = tmpChar; // Guarda o caractere do mapa na matriz
            }

            col++; // Avança para a próxima coluna
        }
    }

    fclose(maps); // Fecha o arquivo após a leitura
    return matrix; // Retorna a matriz do mapa preenchida
}

bool isSolid(char block) {
    // Retorna true se o bloco for um tipo sólido que bloqueia o jogador
    return (block == 'Z');
}

bool isEscada(char block) {
    // S = base da escada, D = topo, H = meio (conforme o Guia DKINF)
    return (block == 'S' || block == 'D' || block == 'H');
}

void printaMatriz(char* matrix) {
    // Imprime a matriz do mapa sem mostrar o jogador
    for (int i = 0; i < NLIN; i++) {
        for (int j = 0; j < NCOL; j++) {
            printf("%c", matrix[i * NCOL + j]);
        }
        printf("\n");
    }
}

void printaMatriz2(char* matrix, const mario player) {
    // Imprime a matriz do mapa mostrando a posição atual do jogador
    for (int i = 0; i < NLIN; i++) {
        for (int j = 0; j < NCOL; j++) {
            if (player.pos[0] == i && player.pos[1] == j) {
                printf("P");
            } else {
                printf("%c", matrix[i * NCOL + j]);
            }
        }
        printf("\n");
    }
}
