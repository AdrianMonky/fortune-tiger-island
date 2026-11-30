
#include <raylib.h>
#include "jogo.h"

/*
 * Redesenha a tela a cada quadro ate uma tecla ser pressionada e a retorna.
 * telaFinal = 0 desenha a exploracao; 1 desenha a tela de fim de jogo.
 * Se a janela for fechada pelo X, retorna KEY_Q para encerrar a partida.
 */
int esperarTecla(Jogo *j, int telaFinal, int resultado) {
    int tecla;

    while (!WindowShouldClose()) {
        BeginDrawing();
        if (telaFinal) {
            desenharFimDeJogo(j, resultado);
        } else {
            desenharJogo(j);
        }
        EndDrawing();

        tecla = GetKeyPressed();
        if (tecla != 0) {
            return tecla;
        }
    }

    return KEY_Q;
}

/*
 * Altera a posicao (linha, coluna) do jogador conforme a direcao pressionada.
 * Pressupoe que movimentoValido() ja verificou limites e paredes (#).
 */
void moverJogador(int *linha, int *coluna, int comando) {
    switch (comando) {
        case KEY_UP:
        case KEY_W:
        case 'w':
            (*linha)--;
            break;

        case KEY_DOWN:
        case KEY_S:
        case 's':
            (*linha)++;
            break;

        case KEY_LEFT:
        case KEY_A:
        case 'a':
            (*coluna)--;
            break;

        case KEY_RIGHT:
        case KEY_D:
        case 'd':
            (*coluna)++;
            break;

        default:
            break;
    }
}
