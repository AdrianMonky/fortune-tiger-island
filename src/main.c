#include "jogo.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define MAPA "../mapas/map1.txt"
#define MAPA_2 "../mapas/map2.txt"
#define MAPA_3 "../mapas/map3.txt"

int main() {
  Jogo jogo = {0};
  jogo.status = TELA_TITULO;
  int confirmarQ = 0;
  int nivel;

  InitWindow(LARGURA_TELA, ALTURA_TELA, "Fortune Tiger Island");
  SetTargetFPS(60);
  carregaTexturas(&jogo);

  while (!WindowShouldClose()) {
    if (jogo.status == TELA_TITULO) {
      BeginDrawing();
      nivel = desenharTelaTitulo();
      EndDrawing();

      if (nivel != 0) {
        char *arquivoMapa = MAPA;
        if (nivel == 2)
          arquivoMapa = MAPA_2;
        else if (nivel == 3)
          arquivoMapa = MAPA_3;

        if (carregarMapa(arquivoMapa, &jogo) == 0) {
          printf("Erro ao carregar o mapa %s!\n", arquivoMapa);
        } else {
          jogo.mapaAtual = arquivoMapa;
          jogo.linhasA = jogo.linhasJ;
          jogo.colunasA = jogo.colunasJ;
          confirmarQ = 0;
          jogo.status = EM_ANDAMENTO;
        }
      }
    } else if (jogo.status == EM_ANDAMENTO) {
      int tecla = esperarTecla(&jogo, 0, 0);
      if (WindowShouldClose() || tecla == 0) {
        break;
      }
      if (tecla == KEY_Q) {
        if (confirmarQ) {
          jogo.status = DESISTIU;
          continue;
        } else {
          confirmarQ = 1;
          snprintf(jogo.msg, TAM_MSG, "Pressione Q novamente para sair!");
          continue;
        }
      } else if (confirmarQ) {
        confirmarQ = 0;
        jogo.msg[0] = '\0';
      }

      if (validaMovimento(&jogo, tecla)) {
        moverJogador(&jogo, tecla);
        atualizaJogador(&jogo);

        if (jogo.status == EM_ANDAMENTO && jogo.energia <= 0) {
          jogo.status = DERROTA;
        }
      }
    } else {
      BeginDrawing();
      mostrarFimDeJogo(&jogo, jogo.status);
      EndDrawing();

      if (IsKeyPressed(KEY_Q)) {
        break;
      }
    }
  }
  descarregaTexturas(&jogo);
  CloseWindow();
  return 0;
}
