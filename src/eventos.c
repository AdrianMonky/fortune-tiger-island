#include "jogo.h"
#include "raylib.h"

#define TAM_CELULA 28
#define ESPACO_CELULA 10
#define RAIO_VISAO 95.0f

void processarCasa(Jogo *j){
      switch (j->mapa[j->linhasJ][j->colunasJ])
      {
      case 'C': //cristal
           j->cristais++;
            break;
      case 'R': //recuperação
            j->energia *= 1.15;
            break;
      case 'A': //armadilha
            j->energia *= 0.85;
            break;
      case 'E': //evento
             escuridao(j);
            break;
      case 'S': //saída
             verificaVitoria(j);
            break;

      default:
            break;
      }
}

int chegouNaSaida(Jogo *j){ //verifica se o jogador está com a quantidade necessária de cristais para ganhar o jogo
      if (j->cristais >= j->minimoCristais){
            return 1;
      }
      return 0;
}

int mostrarFimDeJogo(Jogo *j, int resultado){ //mostra a tela de fim de jogo
      (void)j;
      (void)resultado;
      return 0;
}

void verificaVitoria(Jogo *j){//lógica que verifica se o jogador realmente ganhou o jogo
      if (chegouNaSaida(j))
      {
            mostrarFimDeJogo(j, VITORIA);
      }
      else {
            DrawText("Faltam cristais", 200, 200, 30, GREEN);
      }
      
}

void escuridao(Jogo *j)
{
      j->passosEscuridao = 5;
}

void desenharEscuridao(const Jogo *j)
{
      if (j->passosEscuridao <= 0)
      {
            return;
      }

      int centroX = j->colunasJ * (TAM_CELULA + ESPACO_CELULA) + TAM_CELULA / 2;
      int centroY = j->linhasJ * (TAM_CELULA + ESPACO_CELULA) + TAM_CELULA / 2;

      DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, BLACK);

      BeginBlendMode(BLEND_SUBTRACT_ALPHA);
      DrawCircle(centroX, centroY, RAIO_VISAO, (Color){255, 255, 255, 255});
      EndBlendMode();
}