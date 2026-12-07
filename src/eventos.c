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

  DrawText("Pressione R para reiniciar",
           (LARGURA_TELA - MeasureText("Pressione R para reiniciar", 24)) / 2,
           395, 24, RAYWHITE);
  DrawText("Pressione Q ou ESC para fechar",
           (LARGURA_TELA - MeasureText("Pressione Q ou ESC para fechar", 24)) /
               2,
           435, 24, RAYWHITE);

  if (IsKeyPressed(KEY_R)) {
    reiniciarJogo(j, j->mapaAtual); // implementação inicial, colocar
                                    // sistemma de niveis dps
  }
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

int desenharTelaTitulo(void) {
  ClearBackground(BLACK);
  DrawText("FORTUNE TIGER ISLAND",
           (LARGURA_TELA - MeasureText("FORTUNE TIGER ISLAND", 48)) / 2, 160,
           48, GOLD);
  DrawText("Selecione o nivel:",
           (LARGURA_TELA - MeasureText("Selecione o nivel", 24)) / 2, 245, 24,
           RAYWHITE);
  char *niveis[3] = {"Nivel 1", "Nivel 2", "Nivel 3"};
  int btnLargura = 200;
  int btnAltura = 55;
  int espaco = 30;
  int larguraTotal = (btnLargura * 3) + (espaco * 2);
  int offsetX = (LARGURA_TELA - larguraTotal) / 2;
  int offsetY = 320;

  Vector2 mouse = GetMousePosition();
  int nivel = 0;
  int i;

  for (i = 0; i < 3; i++) {
    Rectangle btn = {(float)(offsetX + i * (btnLargura + espaco)),
                     (float)offsetY, (float)btnLargura, (float)btnAltura};
    int colisao = CheckCollisionPointRec(mouse, btn);
    Color corBtn =
        colisao ? GOLD
                : DARKGRAY; // operador ternario (if else compacto) que decide
                            // se o botao fica gold ou darkgrey dependendo se o
                            // mouse esta ou n encima do botao

    DrawRectangleRounded(btn, 0.25f, 4, corBtn);

    int textoX = (int)btn.x + (btnLargura - MeasureText(niveis[i], 26)) / 2;
    int textoY = (int)btn.y + (btnAltura - 26) / 2;
    DrawText(niveis[i], textoX, textoY, 26, RAYWHITE);

    if (colisao && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      nivel = i + 1;
    }
  }

  // atalho pelo teclado
  int tecla = GetKeyPressed();
  if (tecla == KEY_ONE)
    nivel = 1;
  if (tecla == KEY_TWO)
    nivel = 2;
  if (tecla == KEY_THREE)
    nivel = 3;

  DrawText("ESQ ou fechar janela para sair",
           (LARGURA_TELA - MeasureText("ESQ ou fechar janela para sair", 20)) /
               2,
           440, 20, LIGHTGRAY);

  return nivel;
}
