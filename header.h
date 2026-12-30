#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define RESET            "\033[0m"

#define NEGRITO_VERMELHO "\033[1;31m"
#define NEGRITO_VERDE    "\033[1;32m"
#define NEGRITO_AMARELO  "\033[1;33m"
#define NEGRITO_CIANO    "\033[1;36m"

typedef struct pilha Pilha;

Pilha ***criar(int);
void liberar(Pilha***, int);
void liberarPilha(Pilha*);
int empilhamentoValido(char*, char*, Pilha***, int, int);
int Distribuir(Pilha*** , int, int);
int empilhar(Pilha*, Pilha*);
int Imprimir_tabuleiro(Pilha *** , int);
int jogadaValida(int, Pilha***, int);
