#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>


#define RESET            "\033[0m"

#define NEGRITO_VERMELHO "\033[1;31m"
#define NEGRITO_VERDE    "\033[1;32m"
#define NEGRITO_AMARELO  "\033[1;33m"
#define NEGRITO_CIANO    "\033[1;36m"


typedef struct descritor ** Tabuleiro;
typedef struct descritor Descritor;

Tabuleiro * Criar(int );
int Liberar(Tabuleiro * , int );
int LiberarPilha(Descritor * );
int Distribuir(Tabuleiro * ,int , int );
int Imprimir_tabuleiro(Tabuleiro * , int );
int empilhar(Descritor *, Descritor *);
int empilhamentoValido(char*, char*, Tabuleiro *, int, int);
int *traduzPos(char *);
int FimdeJogo(Tabuleiro *, int , int );
int jogadaValida(int , Tabuleiro * , int );
int empilharFim(Tabuleiro *, int , int );
