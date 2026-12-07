#include "jogo.h"
#include "raylib.h"
#include <stdio.h>
#define TAM 36
#define ESPACO 4

int charValido(char c) {
  switch (c) {
  case '#':
  case 'P':
  case '.':
  case 'C':
  case 'S':
  case 'A':
  case 'E':
  case 'R':
    return 1;
    break;
  default:
    return 0;
  }
}

int carregarMapa(const char *nomeArquivo, Jogo *j) {
  FILE *mapa = fopen(nomeArquivo, "r");
  int i, k;

  /*==========================================================
   *  LEITURA DO ARQUIVO
   *  verificação básica do arquivo e do número de linhas, colunas, cristais e
   energia
   ============================================================*/

  if (mapa == NULL) { // verificação básica se o arquivo abriu
    return 0;
  } else {
    if (fscanf(mapa, "%d %d %d %d", &j->linhas, &j->colunas, &j->energia,
               &j->minimoCristais) !=
        4) { // verifica se o numero de colunas, linhas, energia e minimo de
      fclose(mapa); // cristais foram lidos corretamente, visto que fscanf
                    // retorna o numero de variáveis lidas
      return 0;
    }

    if ((j->colunas > MAX_COLUNAS || j->colunas < 1) ||
        (j->linhas > MAX_LINHAS ||
         j->linhas < 1)) { // verifica se o numero de linhas e colunas
                           // esta dentro do limite
      fclose(mapa);
      return 0;
    }

    if (j->minimoCristais < MIN_CRISTAIS) {
      fclose(mapa);
      return 0;
    }

    /* ====================================================================================
     * LEITURA DO MAPA
     * lemos um por um com fscanf dentro de um laço que vai preencher o vetor
    mapa
    ======================================================================================*/

    for (i = 0; i < j->linhas; i++) {
      for (k = 0; k < j->colunas; k++) {
        if (fscanf(mapa, " %c",
                   &j->mapa[i][k]) !=
            1) { // verifica se os caracteres foram lidos corretamente
          fclose(mapa);
          return 0;
        }
        if (j->mapa[i][k] == 'P') {
          j->linhasJ = i;
          j->colunasJ = k;
        }
        if (charValido(j->mapa[i][k]) != 1) {
          fclose(mapa);
          return 0;
        }
      }
    }
  }
  fclose(mapa);
  return 1;
}

void desenharBlocoComLetra(int x, int y, int tam, Color corFundo,
                           const char *letra, Color corLetra) {
  int margem = 4;
  int tamInterno = tam - (margem * 2);
  DrawRectangleRounded(
      (Rectangle){x + margem, y + margem, tamInterno, tamInterno}, 0.25f, 4,
      corFundo);

  int tamFonte = 20;
  int larguraTexto = MeasureText(letra, tamFonte);
  int textoX = x + (tam - larguraTexto) / 2;
  int textoY = y + (tam - tamFonte) / 2;

  DrawText(letra, textoX, textoY, tamFonte, corLetra);
}

void desenharJogo(Jogo *j) {
  int i, k;
  int x, y;
  int larguraMapa = j->colunas * (TAM + ESPACO) - ESPACO;
  int alturaMapa = j->linhas * (TAM + ESPACO) - ESPACO;
  int offsetX = (LARGURA_TELA - larguraMapa) / 2;
  int offsetY = (ALTURA_TELA - alturaMapa) / 2 - 20;

  for (i = 0; i < j->linhas; i++) {
    for (k = 0; k < j->colunas; k++) {
      // convertemos a posicao da matriz em coordenadas na tela
      x = offsetX + k * (TAM + ESPACO);
      y = offsetY + i * (TAM + ESPACO);

      DrawRectangle(x, y, TAM, TAM,
                    LIGHTGRAY); // caso base: todo o mapa é caminho livre
      switch (j->mapa[i][k]) {
      case '#':
        DrawRectangle(x, y, TAM, TAM, DARKGRAY); // obstaculo
        break;
      case 'P': // jogador
        desenharBlocoComLetra(x, y, TAM, MAGENTA, "P", RAYWHITE);
        break;
      case 'C': // cristal
        DrawCircle(x + TAM / 2, y + TAM / 2, 10, GOLD);
        break;
      case 'R': // recuperacao
        desenharBlocoComLetra(x, y, TAM, DARKGREEN, "+", RAYWHITE);
        break;
      case 'A': // armadilha
        desenharBlocoComLetra(x, y, TAM, RED, "A", RAYWHITE);
        break;
      case 'E': // evento
        desenharBlocoComLetra(x, y, TAM, PURPLE, "E", RAYWHITE);
        break;
      case 'S': // saida
        desenharBlocoComLetra(x, y, TAM, BLUE, "S", RAYWHITE);
        break;
      }
    }
  }

  char energia_str[16];
  char cristal_str[16];
  int energia_x = x + TAM / 2;
  int hud_y = y + TAM / 2;
  int cristal_x = energia_x + MeasureText(energia_str, 24) + 12;

  snprintf(energia_str, sizeof(energia_str), "%d", j->energia);
  DrawText(energia_str, energia_x, hud_y, 24, RAYWHITE);

  snprintf(cristal_str, sizeof(energia_str), "%d", j->cristais);
  DrawText(cristal_str, cristal_x, hud_y, 24, RAYWHITE);

  desenharEscuridao(j);
  if (j->msg[0] != '\0') {
    DrawText(j->msg, 20, ALTURA_TELA - 45, 24, YELLOW);
  }
}

void atualizaJogador(Jogo *j) {
  if (j->mapa[j->linhasA][j->colunasA] != 'S') {
    j->mapa[j->linhasA][j->colunasA] = '.';
  }

  if (j->mapa[j->linhasJ][j->colunasJ] != 'S') {
    j->mapa[j->linhasJ][j->colunasJ] = 'P';
  }
}

int ehTeclaMovimento(int comando) // impede de gastar energia ao apertar uma
                                  // tecla que não é de movimento
{
  return comando == KEY_UP || comando == KEY_W || comando == 'w' ||
         comando == KEY_DOWN || comando == KEY_S || comando == 's' ||
         comando == KEY_LEFT || comando == KEY_A || comando == 'a' ||
         comando == KEY_RIGHT || comando == KEY_D || comando == 'd';
}

int validaMovimento(Jogo *j, int comando) {
  if (!ehTeclaMovimento(comando)) {
    return 0;
  }
  Jogo t = *j; // criamos um Jogo "temporário", uma cópia do jogo atual

  moverJogador(&t, comando); // usamos a função moverJogador para obter o
                             // movimento no jogo "temporário"

  if (t.linhasJ >= j->linhas || t.linhasJ < 0 || t.colunasJ >= j->colunas ||
      t.colunasJ < 0) { // verificamos se o movimento é válido dentro das
                        // condições do mapa
    return 0;
  } else if (t.mapa[t.linhasJ][t.colunasJ] == '#') {
    return 0;
  } else {
    j->energia -= 1;
    j->msg[0] = '\0';
    if (j->passosEscuridao > 0) {
      j->passosEscuridao--;
    }
    return 1;
  }
}
