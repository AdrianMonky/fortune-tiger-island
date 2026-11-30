#include <raylib.h>
#include "jogo.h"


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
 * Altera os indices de linha e coluna na grade do mapa conforme o comando.
 * Como recebe ponteiros, altera diretamente as variaveis passadas na chamada.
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
