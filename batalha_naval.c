#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5  // tamanho do tabuleiro

// Função para inicializar o tabuleiro com água (~)
void inicializa_tabuleiro(char tabuleiro[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            tabuleiro[i][j] = '~';
        }
    }
}

// Função para mostrar o tabuleiro
void mostra_tabuleiro(char tabuleiro[N][N], int mostrar_navios) {
    printf("  ");
    for (int j = 0; j < N; j++) {
        printf("%d ", j);
    }
    printf("\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", i);
        for (int j = 0; j < N; j++) {
            if (!mostrar_navios && tabuleiro[i][j] == 'N') {
                printf("~ ");
            } else {
                printf("%c ", tabuleiro[i][j]);
            }
        }
        printf("\n");
    }
}

// Função para posicionar um navio de 1 célula em posição aleatória
void posiciona_navio(char tabuleiro[N][N]) {
    int x = rand() % N;
    int y = rand() % N;
    tabuleiro[x][y] = 'N';
}

int main() {
    char tabuleiro[N][N];
    int x, y;
    int tentativas = 0;
    int acertou = 0;

    srand(time(NULL));

    inicializa_tabuleiro(tabuleiro);
    posiciona_navio(tabuleiro);

    printf("=== BATALHA NAVAL SIMPLES ===\n");
    printf("Há 1 navio escondido no tabuleiro %dx%d.\n", N, N);

    while (!acertou) {
        mostra_tabuleiro(tabuleiro, 0);
        printf("Digite as coordenadas para atacar (linha coluna): ");
        scanf("%d %d", &x, &y);
        tentativas++;

        if (x < 0 || x >= N || y < 0 || y >= N) {
            printf("Coordenadas inválidas! Tente de novo.\n");
            continue;
        }

        if (tabuleiro[x][y] == 'N') {
            printf("Você acertou o navio! Parabéns!\n");
            tabuleiro[x][y] = 'X';
            acertou = 1;
        } else {
            printf("Água... Tente novamente.\n");
            tabuleiro[x][y] = 'o';
        }
    }

    mostra_tabuleiro(tabuleiro, 1);
    printf("Você venceu em %d tentativas!\n", tentativas);

    return 0;
}
