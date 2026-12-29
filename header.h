#include <stdlib.h>
#include <stdio.h>

typedef struct pilha Pilha;

Pilha ***criar(int);
void liberar(Pilha***, int);
void liberarPilha(Pilha*);
int empilhar(Pilha*, Pilha*);
