#include "jogo.h"
#include <stdio.h>
#include <string.h>

int calculaPontuacao(Jogo *j) {
  int energiaFinal = (j->energia < 0) ? 0 : j->energia;
  int base = ((j->cristais * 100) + (energiaFinal * 10) - (j->turnos * 2)) *
             (j->nivelAtual);
  if (j->status == VITORIA) {
    base += 500;
  }
  return (base < 0) ? 0 : base;
}

int carregarScoresLocais(Score lista[MAX_SCORES]) {
  memset(lista, 0,
         sizeof(Score) *
             MAX_SCORES); // no caso de highscores.bin n existir ainda, garante
                          // que todas as entradas de um score comecem em zero
                          // ao invés de conter lixo de memoria

  FILE *scores = fopen(ARQUIVO_SCORES, "rb");
  if (scores == NULL) {
    return 0;
  }

  if (fread(lista, sizeof(Score), MAX_SCORES, scores) != MAX_SCORES) {
    fclose(scores);
    return 0;
  }

  fclose(scores);
  return 1;
}

int salvarScoresLocais(Score novoScore) {
  int i, j;
  Score lista[MAX_SCORES];
  carregarScoresLocais(lista);

  for (i = 0; i < MAX_SCORES; i++) {
    if (novoScore.pontuacao >= lista[i].pontuacao) {
      for (j = MAX_SCORES - 1; j > i; j--) {
        lista[j] = lista[j - 1];
      }
      lista[i] = novoScore;
      break;
    }
  }

  FILE *scores = fopen(ARQUIVO_SCORES, "wb");
  if (scores == NULL) {
    return 0;
  }

  if (fwrite(lista, sizeof(Score), MAX_SCORES, scores) != MAX_SCORES) {
    fclose(scores);
    return 0;
  }

  fclose(scores);
  return 1;
}
