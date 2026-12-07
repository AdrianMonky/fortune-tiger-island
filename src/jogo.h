#ifndef JOGO_H
#define JOGO_H

#include "raylib.h"
// CONSTANTES DO JOGO
#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_MSG 80
#define EM_ANDAMENTO 1
#define VITORIA 2
#define DERROTA 3
#define DESISTIU 4
#define ALTURA_TELA 750
#define LARGURA_TELA 1160
#define MIN_CRISTAIS 3
#define TELA_TITULO 0
#define TELA_JOGO 1
#define TAM_CEL 36
#define ESPACO_CEL 4

typedef struct {
  Texture2D chao;
  Texture2D parede;
  Texture2D jogador;
  Texture2D cristal;
  Texture2D recuperacao;
  Texture2D armadilha;
  Texture2D evento;
  Texture2D saida;
} Texturas;

typedef struct {
  char mapa[MAX_LINHAS][MAX_COLUNAS];
  int linhas, colunas;   // dimensões lidas do arquivo
  int linhasJ, colunasJ; // posição do jogador
  int linhasA, colunasA; // posição anterior do jogador
  int energia;
  int minimoCristais;
  int cristais, turnos;
  char msg[TAM_MSG];
  int passosEscuridao;
  int status;
  int spritesOn;
  Texturas texturas;
  char *mapaAtual;
} Jogo;

/*
 *=====================================================
 * FUNÇÕES DO JOGADOR
 *=====================================================
 */
int esperarTecla(Jogo *j, int telaFinal, int resultado);
void moverJogador(Jogo *jogo, int comando);
/*
 * ===================================================
 *  FUNÇÕES DO MAPA
 * ===================================================
 */

int charValido(char c);
int carregarMapa(const char *nomeArquivo, Jogo *j);
void carregaTexturas(Jogo *j);
void descarregaTexturas(Jogo *j);
void desenharBlocoComLetra(int x, int y, int tam, Color corFundo,
                           const char *letra, Color corLetra);
void desenharJogo(Jogo *j);
void desenharJogoSprites(const Jogo *j, int offsetX, int offsetY);
void atualizaJogador(Jogo *j);
int validaMovimento(Jogo *j, int comando);
void reiniciarJogo(Jogo *j, const char *nomeArquivo);

/*
 * ===================================================
 *  FUNÇÕES DE EVENTOS
 * ===================================================
 */
void processarCasa(Jogo *j);
void verificaVitoria(Jogo *j);
int mostrarFimDeJogo(Jogo *j, int resultado);
int chegouNaSaida(Jogo *j);
void escuridao(Jogo *j);
void desenharEscuridao(const Jogo *j);
int desenharTelaTitulo(void);

#endif // !JOGO_H
