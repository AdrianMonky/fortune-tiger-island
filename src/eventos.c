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
    DrawText("VITORIA! Voce escapou da ilha!", 220, 90, 36, GOLD);
  } else if (resultado == DERROTA) {
    DrawText("DERROTA! Sua energia acabou.", 220, 90, 36, RED);
  } else if (resultado == DESISTIU) {
    DrawText("VOCE SAIU DO JOGO.", 220, 90, 36, LIGHTGRAY);
  }

  // stats da jogada
  char cristaisStr[64], turnosStr[64], energiaStr[64], pontosStr[64];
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
  snprintf(pontosStr, sizeof(pontosStr), "Pontuação total: %d",
           calculaPontuacao(j));

  DrawText(cristaisStr, 220, 145, 24, RAYWHITE);
  DrawText(turnosStr, 220, 175, 24, RAYWHITE);
  DrawText(energiaStr, 220, 205, 24, RAYWHITE);
  DrawText(pontosStr, 220, 235, 24, GOLD);

  desenharRankingLocal(j->topScores, 220, 295);

  DrawText("Pressione R para reiniciar",
           (LARGURA_TELA - MeasureText("Pressione R para reiniciar", 24)) / 2,
           520, 24, RAYWHITE);
  DrawText("Pressione Q ou ESC para fechar",
           (LARGURA_TELA - MeasureText("Pressione Q ou ESC para fechar", 24)) /
               2,
           560, 24, RAYWHITE);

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

int desenharTelaTitulo(Jogo *j) {
  //----------------Titulo---------------------
  ClearBackground(BLACK);
  DrawText("FORTUNE TIGER ISLAND",
           (LARGURA_TELA - MeasureText("FORTUNE TIGER ISLAND", 48)) / 2, 110,
           48, GOLD);

  //----------------Nome do Jogador---------------------
  DrawText("Digite o seu nome:",
           (LARGURA_TELA - MeasureText("Digite o seu nome:", 22)) / 2, 185, 22,
           RAYWHITE);
  int boxLargura = 320;
  int boxAltura = 44;
  Rectangle textoBox = {(LARGURA_TELA - boxLargura) / 2.0f, 218.0f,
                        (float)boxLargura, (float)boxAltura};

  int key = GetCharPressed();
  while (key > 0) {
    int tam = strlen(j->nomeJogador);
    if ((key >= 32) && (key <= 125) &&
        (tam <
         MAX_NOME -
             1)) { // garantimos que o nome tera caracteres "printaveis" dentro
                   // da tabela ASCII e não passará do tamanho permitido de nome
      j->nomeJogador[tam] =
          (char)key; // transformamos o int recebido por GetCharPressed em seu
                     // caractere correspondente na tabela ASCII
      j->nomeJogador[tam + 1] = '\0';
    }
    key = GetCharPressed(); // chamamos denovo pra trocar
  }

  if (IsKeyPressed(KEY_BACKSPACE)) { // Mecanica de apagar texto
    int tam = strlen(j->nomeJogador);
    if (tam > 0) {
      j->nomeJogador[tam - 1] = '\0';
    }
  }

  DrawRectangleRec(textoBox, DARKGRAY);
  DrawRectangleLinesEx(textoBox, 2, GOLD);

  char textoExibido[MAX_NOME + 2];
  int mostrarCursor = ((int)(GetTime() * 2) % 2) == 0;
  snprintf(textoExibido, sizeof(textoExibido), "%s%s", j->nomeJogador,
           mostrarCursor ? "_" : "");
  int textoNomeX = (int)textoBox.x + 14;
  int textoNomeY = (int)textoBox.y + (boxAltura - 24) / 2;
  DrawText(textoExibido, textoNomeX, textoNomeY, 24, RAYWHITE);

  //---------Selecao de nivel----------------------
  DrawText("Selecione o nivel:",
           (LARGURA_TELA - MeasureText("Selecione o nivel", 24)) / 2, 290, 24,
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

void desenharRankingLocal(Score lista[MAX_SCORES], int x, int y) {
  int i;

  DrawText("TOP 5 SCORES", x, y, 24, GOLD);

  for (i = 0; i < MAX_SCORES; i++) {
    char linha[96];
    if (lista[i].pontuacao > 0) {
      snprintf(linha, sizeof(linha), "%d. %-15s %5d pts  (Nv.%d | %dC | %dT)",
               i + 1, lista[i].nome, lista[i].pontuacao, lista[i].nivel,
               lista[i].cristais, lista[i].turnos);
    } else {
      snprintf(linha, sizeof(linha), "%d. ---", i + 1);
    }
    DrawText(linha, x, y + 34 + (i * 28), 20, RAYWHITE);
  }
}
