#include "jogo.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>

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
  int playerCont = 0;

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
          playerCont++;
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

  if (playerCont != 1) {
    return 0;
  }

  return 1;
}

void carregaTexturas(Jogo *j) {
  j->texturas.chao = LoadTexture("../sprites/caminho.png");
  j->texturas.parede = LoadTexture("../sprites/obstaculo.png");
  j->texturas.jogador = LoadTexture("../sprites/player.png");
  j->texturas.cristal = LoadTexture("../sprites/cristal.png");
  j->texturas.recuperacao = LoadTexture("../sprites/recuperacao.png");
  j->texturas.armadilha = LoadTexture("../sprites/armadilha.png");
  j->texturas.evento = LoadTexture("../sprites/evento.png");
  j->texturas.saida = LoadTexture("../sprites/saida.png");
}

void descarregaTexturas(Jogo *j) {
  UnloadTexture(j->texturas.chao);
  UnloadTexture(j->texturas.parede);
  UnloadTexture(j->texturas.jogador);
  UnloadTexture(j->texturas.cristal);
  UnloadTexture(j->texturas.recuperacao);
  UnloadTexture(j->texturas.armadilha);
  UnloadTexture(j->texturas.evento);
  UnloadTexture(j->texturas.saida);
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
  int larguraMapa = j->colunas * (TAM_CEL + ESPACO_CEL) - ESPACO_CEL;
  int alturaMapa = j->linhas * (TAM_CEL + ESPACO_CEL) - ESPACO_CEL;
  int offsetX = (LARGURA_TELA - larguraMapa) / 2;
  int offsetY = (ALTURA_TELA - alturaMapa) / 2 - 20;
  const char *textoBtn = "Mudar para Sprites";
  int btnTamFonte = 20;
  int btnAltura = 34;
  int btnLargura = MeasureText(textoBtn, btnTamFonte) + 24;
  Rectangle btn = {(LARGURA_TELA - btnLargura) / 2.0f, 12.0f, (float)btnLargura,
                   (float)btnAltura};

  // mecanica do botao de trocar pra sprites
  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
      CheckCollisionPointRec(GetMousePosition(), btn)) {
    j->spritesOn = !j->spritesOn; // alterna entre 1 e 0
  }

  Color corBtn = j->spritesOn
                     ? DARKGREEN
                     : RED; // operador ternario (if else compacto) faz do botao
                            // verde se ativado ou vermelho se n
  DrawRectangleRounded(btn, 0.25f, 4, corBtn);
  DrawText(textoBtn, (int)btn.x + 12, (int)btn.y + 7, btnTamFonte, RAYWHITE);

  if (j->spritesOn) {
    desenharJogoSprites(j, offsetX, offsetY);
  } else {
    for (i = 0; i < j->linhas; i++) {
      for (k = 0; k < j->colunas; k++) {
        // convertemos a posicao da matriz em coordenadas na tela
        x = offsetX + k * (TAM_CEL + ESPACO_CEL);
        y = offsetY + i * (TAM_CEL + ESPACO_CEL);

        DrawRectangle(x, y, TAM_CEL, TAM_CEL,
                      LIGHTGRAY); // caso base: todo o mapa é caminho livre
        switch (j->mapa[i][k]) {
        case '#':
          DrawRectangle(x, y, TAM_CEL, TAM_CEL, DARKGRAY); // obstaculo
          break;
        case 'P': // jogador
          desenharBlocoComLetra(x, y, TAM_CEL, MAGENTA, "P", RAYWHITE);
          break;
        case 'C': // cristal
          DrawCircle(x + TAM_CEL / 2, y + TAM_CEL / 2, 10, GOLD);
          break;
        case 'R': // recuperacao
          desenharBlocoComLetra(x, y, TAM_CEL, DARKGREEN, "+", RAYWHITE);
          break;
        case 'A': // armadilha
          desenharBlocoComLetra(x, y, TAM_CEL, RED, "A", RAYWHITE);
          break;
        case 'E': // evento
          desenharBlocoComLetra(x, y, TAM_CEL, PURPLE, "?", RAYWHITE);
          break;
        case 'S': // saida
          desenharBlocoComLetra(x, y, TAM_CEL, BLUE, "S", RAYWHITE);
          break;
        }
      }
    }
  }

  desenharEscuridao(j);

  // ----------------------------------
  // HUD do jogo
  // ----------------------------------
  char hudStatus[128];
  const char *help = "WASD para mover  Q para desistir";
  int tamFonte = 24;

  snprintf(hudStatus, sizeof(hudStatus),
           "Energia: %d Cristais: %d/%d Turnos: %d", j->energia, j->cristais,
           j->minimoCristais, j->turnos);

  int hudY = offsetY + alturaMapa + 18;
  int statusX = (LARGURA_TELA - MeasureText(hudStatus, tamFonte)) / 2;
  int controlesX = (LARGURA_TELA - MeasureText(help, 20)) / 2;

  DrawText(hudStatus, statusX, hudY, tamFonte, RAYWHITE);
  DrawText(help, controlesX, hudY + 30, 20, RAYWHITE);

  if (j->msg[0] != '\0') {
    int msgX = (LARGURA_TELA - MeasureText(j->msg, 22)) / 2;
    DrawText(j->msg, msgX, offsetY - 35, 22, YELLOW);
  }
}

static void
desenharSpriteCel(Texture2D tex, int x,
                  int y) { // usamos static pra fazer essa função "privada"
                           // somente para mapa.c mexer e usar
  Rectangle origem = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
  Rectangle destino = {(float)x, (float)y, (float)TAM_CEL, (float)TAM_CEL};
  DrawTexturePro(tex, origem, destino, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}

void desenharJogoSprites(const Jogo *j, int offsetX, int offsetY) {
  int i, k;

  // simplesmente traduzo desenharJogo mas pra sprites
  for (i = 0; i < j->linhas; i++) {
    for (k = 0; k < j->colunas; k++) {
      int x = offsetX + k * (TAM_CEL + ESPACO_CEL);
      int y = offsetY + i * (TAM_CEL + ESPACO_CEL);

      desenharSpriteCel(j->texturas.chao, x, y);

      switch (j->mapa[i][k]) {
      case '#': // parede
        desenharSpriteCel(j->texturas.parede, x, y);
        break;
      case 'P': // jogador
        desenharSpriteCel(j->texturas.jogador, x, y);
        break;
      case 'C': // cristal
        desenharSpriteCel(j->texturas.cristal, x, y);
        break;
      case 'R': // recuperacao
        desenharSpriteCel(j->texturas.recuperacao, x, y);
        break;
      case 'A': // armadilha
        desenharSpriteCel(j->texturas.armadilha, x, y);
        break;
      case 'E': // evento
        desenharSpriteCel(j->texturas.evento, x, y);
        break;
      case 'S': // saida
        desenharSpriteCel(j->texturas.saida, x, y);
        break;
      }
    }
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
    snprintf(j->msg, TAM_MSG, "Não pode atravessar obstáculo");
    return 0;
  } else if (t.mapa[t.linhasJ][t.colunasJ] == '#') {
    snprintf(j->msg, TAM_MSG, "Não pode atravessar obstáculo");
    return 0;
  } else {
    j->energia -= 1;
    j->turnos++;
    j->msg[0] = '\0';
    if (j->passosEscuridao > 0) {
      j->passosEscuridao--;
    }
    return 1;
  }
}

void reiniciarJogo(Jogo *j, const char *nomeArquivo) {
  Texturas texturaSave = j->texturas;
  int estadoSpriteSave = j->spritesOn;
  int nivelSave = j->nivelAtual;
  char *mapaAtualSave = j->mapaAtual;
  char nomeSave[MAX_NOME];
  memcpy(nomeSave, j->nomeJogador, MAX_NOME);
  Score topScoresSave[MAX_SCORES];
  memcpy(topScoresSave, j->topScores, sizeof(topScoresSave));

  *j = (Jogo){0};

  j->texturas = texturaSave;
  j->spritesOn = estadoSpriteSave;
  j->nivelAtual = nivelSave;
  j->mapaAtual = mapaAtualSave;
  memcpy(j->nomeJogador, nomeSave, MAX_NOME);
  memcpy(j->topScores, topScoresSave, sizeof(topScoresSave));

  if (carregarMapa(nomeArquivo, j)) {
    j->linhasA = j->linhasJ;
    j->colunasA = j->colunasJ;
    j->status = EM_ANDAMENTO;
  }
}
