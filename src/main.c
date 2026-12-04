#include "jogo.h"
#include "raylib.h"
#include <stdio.h>

#define MAPA "../mapas/map1.txt"

int main() {
  Jogo jogo;
  int comando, resultado, jogarDeNovo;

  if (carregarMapa(MAPA, &jogo) == 0) {
    printf("Erro ao carregar o mapa/ mapa inválido!");
  } else {
    while (!WindowShouldClose()) {
      BeginDrawing();
      desenharJogo(&jogo);
      if (validaMovimento(&jogo, esperarTecla(&jogo, 0, 0))) {
        moverJogador(jogo->linhasJ, jogo->colunasJ, esperarTecla(&jogo, 0, 0));
      }
      atualizaJogador(&jogo);
    }
  }

  return 0;
}
