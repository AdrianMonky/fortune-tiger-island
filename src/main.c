#include "jogo.h"
#include "raylib.h"
#include <stdio.h>

#define MAPA "../mapas/map1.txt"

int main() {
  Jogo jogo = {0};
  int iniciado = 0;

  InitWindow(LARGURA_TELA, ALTURA_TELA, "Fortune Tiger Island");
  SetTargetFPS(60);

  if (carregarMapa(MAPA, &jogo) == 0) {
    printf("Erro ao carregar o mapa/ mapa inválido!");
  }
  else
  {
    jogo.linhasA = jogo.linhasJ;
    jogo.colunasA = jogo.colunasJ;

    while (!WindowShouldClose() && !iniciado)
    {
      int tecla = GetKeyPressed();
      if (tecla == KEY_ENTER || tecla == KEY_SPACE)
      {
        iniciado = 1;
      }

      BeginDrawing();
      desenharTelaTitulo();
      EndDrawing();
    }

    while (!WindowShouldClose())
    {
      int tecla = esperarTecla(&jogo, 0, 0);
      if (WindowShouldClose() || tecla == 0)
      {
        break;
      }

      if (validaMovimento(&jogo, tecla))
      {
        moverJogador(&jogo, tecla);
        atualizaJogador(&jogo);
      }
    }
  }
  CloseWindow();
  return 0;
}
