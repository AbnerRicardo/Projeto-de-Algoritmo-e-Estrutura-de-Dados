#include "header.h"

struct elemento {
	int i; //teste
	struct elemento *prox;
};

typedef struct elemento Elemento;

struct pilha {
	Elemento *topo;
	int qtd;
};

Pilha ***criar(int tam) {
	Pilha ***matriz = (Pilha***)malloc(tam*sizeof(Pilha**));
	if(matriz != NULL) {
//----------------------------------------------------------------------------//
		for(int i = 0; i < tam; i++) {
			matriz[i] = NULL;
		}
		for(int i = 0; i < tam; i++) {
			matriz[i] = (Pilha**)malloc(tam*sizeof(Pilha*));
		}
//----------------------------------------------------------------------------//
		for(int i = 0; i < tam; i++) {
			if(matriz[i] != NULL) {
				for(int j = 0; j < tam; j++) {
					matriz[i][j] = NULL;
				}
			}
		}
		for(int i = 0; i < tam; i++) {
			if(matriz[i] != NULL) {
				for(int j = 0; j < tam; j++) {
					matriz[i][j] = (Pilha*)malloc(sizeof(Pilha));
					if(matriz[i][j] != NULL) {
						matriz[i][j]->qtd = 0;
						matriz[i][j]->topo = NULL;
					} else {
						liberar(matriz, tam);
						return NULL;
					}
				}
			} else {
				liberar(matriz, tam);
				return NULL;
			}
		}
//----------------------------------------------------------------------------//
	}
	return matriz;
};

void liberar(Pilha ***matriz, int tam) {
	if(matriz == NULL) return;
	for(int i = 0; i < tam; i++) {
		if(matriz[i] != NULL) {
			for(int j = 0; j < tam; j++) {
				liberarPilha(matriz[i][j]);
				free(matriz[i][j]);
			}
			free(matriz[i]);
		}
	}
	free(matriz);
};

void liberarPilha(Pilha *pilha) {
	if(pilha == NULL) return;
	while(pilha->topo != NULL) {
		Elemento* aux = pilha->topo;
		pilha->topo = pilha->topo->prox;
		free(aux);
	}
};
