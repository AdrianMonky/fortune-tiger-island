#include "jogo.h"
#include "raylib.h"
#include <math.h>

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
      (void) j;
      ClearBackground(BLACK);
      if (resultado == 1) {
            DrawText("FORTUNE TIGER ISLAND", 220, 220, 48, GOLD);
            DrawText("Pressione ENTER ou ESPAÇO para jogar", 240, 320, 24, RAYWHITE);
            DrawText("Q ou fechar janela para sair", 240, 370, 20, LIGHTGRAY);
      }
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

void escuridao(Jogo *j) //habilita o efeito de escuridão do evento especial
{
      j->passosEscuridao = 5;
}

void desenharEscuridao(const Jogo *j) //realmente desenha a escuridão do evento especial
{
      if (j->passosEscuridao <= 0)
      {
            return;
      }

      float centroX = (j->colunasJ * (TAM_CELULA + ESPACO_CELULA) + TAM_CELULA / 2);
      float centroY = (j->linhasJ * (TAM_CELULA + ESPACO_CELULA) + TAM_CELULA / 2);

      DrawRing(
          (Vector2){centroX, centroY},
          RAIO_VISAO - 15,
          1500.0f,
          0.0f,
          360.0f,
          64,
          (Color){0, 0, 0, 120});
      DrawRing(
          (Vector2){centroX, centroY},
          RAIO_VISAO,
          1500.0f,
          0.0f,
          360.0f,
          64,
          BLACK);
}

void desenharTelaTitulo(void)
{
      ClearBackground(BLACK);
      DrawText("FORTUNE TIGER ISLAND", 220, 220, 48, GOLD);
      DrawText("Pressione ENTER ou ESPAÇO para jogar", 240, 320, 24, RAYWHITE);
      DrawText("Q ou fechar janela para sair", 240, 370, 20, LIGHTGRAY);
}