#include "jogo.h"
#include <raylib.h>

int esperarTecla(Jogo *j, int telaFinal, int resultado) {
  int tecla;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLACK);
    if (telaFinal) {
      mostrarFimDeJogo(j, resultado);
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
void moverJogador(Jogo *jogo, int comando) {
  jogo->linhasA = jogo->linhasJ;
  jogo->colunasA = jogo->colunasJ;

  switch (comando) {
  case KEY_UP:
  case KEY_W:
  case 'w':
    jogo->linhasJ--;
    processarCasa(jogo);
    break;

  case KEY_DOWN:
  case KEY_S:
  case 's':
    jogo->linhasJ++;
    processarCasa(jogo);
    break;

  case KEY_LEFT:
  case KEY_A:
  case 'a':
    jogo->colunasJ--;
    processarCasa(jogo);
    break;

  case KEY_RIGHT:
  case KEY_D:
  case 'd':
    jogo->colunasJ++;
    processarCasa(jogo);
    break;

  default:
    break;
  }
}
