#include "jogo.h"
#include "raylib.h"

void processarCasa(Jogo *j){
      switch (j->mapa[j->linhasJ][j->colunasJ])
      {
      case 'C':
           j->cristais++;
           j->mapa[j->linhasJ][j->colunasJ] = '.';
            break;
      case 'R':
            j->energia *= 1.15;
            j->mapa[j->linhasJ][j->colunasJ] = '.';
            break;
      case 'A':
            j->energia *= 0.85;
            j->mapa[j->linhasJ][j->colunasJ] = '.';
            break;
      case 'E':
            /* escuridao(j) */
            j->mapa[j->linhasJ][j->colunasJ] = '.';
            break;
      case 'S':
             verificaVitoria(j);
            break;

      default:
            break;
      }
}

int chegouNaSaida(Jogo *j){
      if (j->cristais >= j->minimoCristais){
            return 1;
      }
      return 0;
}
int mostrarFimDeJogo(Jogo *j, int resultado){
      (void)j;
      (void)resultado;
      return 0;
}

void verificaVitoria(Jogo *j){
      if (chegouNaSaida(j))
      {
            mostrarFimDeJogo(j, VITORIA);
      }
      else {
            DrawText("Faltam cristais", 200, 200, 30, GREEN);
      }
      
}