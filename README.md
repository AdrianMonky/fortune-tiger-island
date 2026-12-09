# Fortune Tiger Island
  **Trabalho Final da cadeira de Algoritmos e Programação, UFRGS** <br>
  Feito por: <br>
  Adriano Rehbein Vieira (00615624) <br>
  Augusto Martins Almeida (00612858) <br>
  Bernardo Retzlaff Severo (00290898) <br>
## Descrição
  Esse trabalho foi feito por três estudantes de CiC na UFRGS, para demonstrar os aprendizados dentro da disciplina de Algoritmos e Programação nesse semestre.<br>
  O trabalho toma a forma de um jogo de computador, feito na linguagem C usando a biblioteca raylib, em que o jogador deve coletar um número de cristais para poder escapar de uma "ilha".
  O jogador tem uma energia limitada, com cada movimento custando 1 de energia, e deve evitar armadilhas (que tiram 4 de energia). O jogador pode também ter contato com o evento especial, em que a
  ilha escurece e o seu campo de visão fica limitado por 5 turnos. O jogador não pode sair da ilha antes de coletar o número minimo de cristais.<br>
  Ao terminar o jogo, o score do jogador é calculado pela seguinte fórmula: ((cristaisPegos * 100) + (energiaRestante * 10) - (turnos * 2)) * nivel, onde 1 é o mapa fácil, 2 o médio e 3 o difícil,    mais um bônus de 500 pontos se o jogador ganha, e é salvo em um arquivo binário, que é carregado ao final de cada partida, mostrando o ranking dos 5 maiores scores.

  ### Módulos e div. de responsabilidades
  * **eventos.c:** desenha a tela de título, as telas finais (VITORIA, DERROTA e DESISTENCIA), o evento especial e outros eventos do jogo (armadilhas, recuperações e cristais), além de verificar
    se o jogador pode terminar o mapa (se tem cristais o suficiente), permitir que ele desista apertando Q e desenhar os rankings da tela final;
  * **jogador.c:** obtem a tecla pressionada pelo jogador e move a posição do jogador de acordo com a tecla apertada;
  * **jogo.h:** biblioteca do jogo, contém constantes usadas por mais de dois módulos e protótipos de todas as funções de cada módulo;
  * **main.c:** o jogo em si. Inicializa a janela, começa o desenho de frames e começa o loop do jogo e da tela de fim;
  * **mapa.c:** carrega e desenha o mapa (em ambos quadrados da raylib e em sprites), carrega texturas dos sprites, atualiza a posição do jogador no mapa após o movimento de jogador.c, verifica e     valida o movimento de jogador.c (para que não bata em uma parede) e reinicia as estatísticas do jogo se o jogador decidir reiniciar;
  * **score.c:** lida com o carregamento e escrita do arquivo de rankings e define e calcula a formula do score.

## Comandos 
  Os comandos para controlar o tigrinho/jogador são:
  * **WASD/Setinhas:** Controlam o personagem nas direções cima, baixo, esquerda e direita;
  * **Q:** Desiste da partida;

## Mapas
  O jogo oferece três opções de mapas: um fácil, um médio e outro díficil, que são carregados e lidos de documentos .txt por meio de fopen e fscanf.<br>
  Os caminhos garantidos para cada mapa são:

  ### Mapa 1 (Fácil)
  > D×4, A, S×2, A, D×3, S×3, D, W, A, W×2, D×6, A, S×3, D×3
  ### Mapa 2 (Médio)
  > S×2, D×2, A×2, S×4, D×7, S×3, D, W, A, W×2, D×12, W×4, A×2, D×2, S×7, A
  ### Mapa 3 (Díficil)
  > D×3, S, D, S×3, A, S, D×4, S×2, D, S, D×2, W, D×4, S, D×2, S, A, S×3, D×7

## Como compilar e executar
Em um sistema linux com raylib instalada (localmente ou pelo package manager), clone o repositório e execute os seguintes comandos pelo terminal:
```bash
cd fortune-tiger-island
cd src
gcc -std=c11 -Wall -Wextra -o jogo *.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./jogo
```

## Testes
  Todos os testes propostos no enunciado foram realizados e concluídos com sucesso
  


