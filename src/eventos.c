#include "jogo.h"
#include "raylib.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define RAIO_VISAO 95.0f

void processarCasa(Jogo *j) {
  switch (j->mapa[j->linhasJ][j->colunasJ]) {
  case 'C': // cristal
    j->cristais++;
    snprintf(j->msg, TAM_MSG, "Voce coletou um cristal! (%d/%d)", j->cristais,
             j->minimoCristais);
    break;
  case 'R': // recuperação
    j->energia *= 1.15;
    break;
  case 'A': // armadilha
    j->energia *= 0.85;
    break;
  case 'E': // evento
    escuridao(j);
    break;
  case 'S': // saída
    verificaVitoria(j);
    break;

  default:
    break;
  }
}

int chegouNaSaida(Jogo *j) { // verifica se o jogador está com a quantidade
                             // necessária de cristais para ganhar o jogo
  if (j->cristais >= j->minimoCristais) {
    return 1;
  }
  return 0;
}

void verificaVitoria(
    Jogo *j) // lógica que verifica se o jogador realmente ganhou o jogo
{
  if (chegouNaSaida(j)) {
    j->status = VITORIA;
  } else {
    snprintf(j->msg, TAM_MSG, "Faltam cristais! (%d/%d)", j->cristais,
             j->minimoCristais);
  }
}

int mostrarFimDeJogo(Jogo *j, int resultado) {
  (void)j;
  ClearBackground(BLACK);

  if (resultado == VITORIA) {
    DrawText("VITORIA! Voce escapou da ilha!", 220, 200, 36, GOLD);
  } else if (resultado == DERROTA) {
    DrawText("DERROTA! Sua energia acabou.", 220, 200, 36, RED);
  } else if (resultado == DESISTIU) {
    DrawText("VOCE SAIU DO JOGO.", 220, 200, 36, LIGHTGRAY);
  }

  // stats da jogada
  char cristaisStr[64], turnosStr[64], energiaStr[64];
  int energiaFinal = (j->energia < 0)
                         ? 0
                         : j->energia; // op. ternario (if else compacto) proibe
                                       // mostrar energia negativa (em caso de
                                       // derrota com armadilha, por exemplo)

  snprintf(cristaisStr, sizeof(cristaisStr),
           "Cristais coletados: %d (minimo %d)", j->cristais,
           j->minimoCristais);
  snprintf(turnosStr, sizeof(turnosStr), "Turnos: %d", j->turnos);
  snprintf(energiaStr, sizeof(energiaStr), "Energia restante: %d",
           energiaFinal);

  DrawText(cristaisStr, 220, 250, 24, RAYWHITE);
  DrawText(turnosStr, 220, 285, 24, RAYWHITE);
  DrawText(energiaStr, 220, 320, 24, RAYWHITE);

  DrawText("Pressione Q ou ESC para fechar", 220, 390, 24, RAYWHITE);
  return 0;
}

void escuridao(Jogo *j) // habilita o efeito de escuridão do evento especial
{
  j->passosEscuridao = 5;
}

void desenharEscuridao(
    const Jogo *j) // realmente desenha a escuridão do evento especial
{
  if (j->passosEscuridao <= 0) {
    return;
  }
  int larguraMapa = j->colunas * (TAM_CEL + ESPACO_CEL) - ESPACO_CEL;
  int alturaMapa = j->linhas * (TAM_CEL + ESPACO_CEL) - ESPACO_CEL;
  int offsetX = (LARGURA_TELA - larguraMapa) / 2;
  int offsetY = (ALTURA_TELA - alturaMapa) / 2 - 20;
  float centroX =
      offsetX + (j->colunasJ * (TAM_CEL + ESPACO_CEL) + TAM_CEL / 2.0f);
  float centroY =
      offsetY + (j->linhasJ * (TAM_CEL + ESPACO_CEL) + TAM_CEL / 2.0f);

  DrawRing((Vector2){centroX, centroY}, RAIO_VISAO - 15, 1500.0f, 0.0f, 360.0f,
           64, (Color){0, 0, 0, 120});
  DrawRing((Vector2){centroX, centroY}, RAIO_VISAO, 1500.0f, 0.0f, 360.0f, 64,
           BLACK);
}

void desenharTelaTitulo(void) {
  ClearBackground(BLACK);
  DrawText("FORTUNE TIGER ISLAND", 220, 220, 48, GOLD);
  DrawText("Pressione ENTER ou ESPAÇO para jogar", 240, 320, 24, RAYWHITE);
  DrawText("Q ou fechar janela para sair", 240, 370, 20, LIGHTGRAY);
}
