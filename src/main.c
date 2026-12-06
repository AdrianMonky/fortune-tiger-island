#include "jogo.h"
#include "raylib.h"
#include <stdio.h>

#define MAPA "../mapas/map1.txt"

int main() {
  Jogo jogo = {0};
  int confirmarQ = 0;

  InitWindow(LARGURA_TELA, ALTURA_TELA, "Fortune Tiger Island");
  SetTargetFPS(60);

  if (carregarMapa(MAPA, &jogo) == 0) {
    printf("Erro ao carregar o mapa/ mapa inválido!");
  }
  else
  {
    jogo.linhasA = jogo.linhasJ;
    jogo.colunasA = jogo.colunasJ;

    while (!WindowShouldClose() && jogo.status != EM_ANDAMENTO)
    {
      int tecla = GetKeyPressed();
      if (tecla == KEY_ENTER || tecla == KEY_SPACE)
      {
       jogo.status = EM_ANDAMENTO;
      }

      BeginDrawing();
      desenharTelaTitulo();
      EndDrawing();
    }

    while (!WindowShouldClose() && jogo.status == EM_ANDAMENTO)
    {
      int tecla = esperarTecla(&jogo, 0, 0);
      if (WindowShouldClose() || tecla == 0)
      {
        break;
      }

      if (tecla == 'q' || tecla == 'Q' || tecla == KEY_Q)
      {
        if (confirmarQ)
        {
          jogo.status = DESISTIU;
          break;
        }
        else
        {
          confirmarQ = 1;
          DrawText("Pressione q novamente para desistir.", (LARGURA_TELA / 2) - (MeasureText("Pressione q novamente para desistir.", 24)/2), ALTURA_TELA/2, 24, WHITE);
          continue;
        }
      }
      else
      {
        confirmarQ = 0;
      }

      if (validaMovimento(&jogo, tecla))
      {
        moverJogador(&jogo, tecla);
        atualizaJogador(&jogo);

        if (jogo.status == EM_ANDAMENTO && jogo.energia <= 0)
        {
          jogo.status = DERROTA;
        }
      }
    }

    while (!WindowShouldClose() && jogo.status != EM_ANDAMENTO)
    {
      BeginDrawing();
      mostrarFimDeJogo(&jogo, jogo.status);
      EndDrawing();
    }
  }

  CloseWindow();
  return 0;
}
