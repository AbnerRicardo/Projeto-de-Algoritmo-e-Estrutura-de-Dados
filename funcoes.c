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
			matriz[i] = NULL; //Inicializa como null pq se alguma alocacao falhar e a funcao liberar() for chamada, ocorrera um erro. EX: matriz[2] falhou ent = NULL, mas o tamanho mandado para o liberar foi 4, entao matriz[3] != NULL;
		}
		for(int i = 0; i < tam; i++) {
			matriz[i] = (Pilha**)malloc(tam*sizeof(Pilha*));
		}
//----------------------------------------------------------------------------//
		for(int i = 0; i < tam; i++) {
			if(matriz[i] != NULL) {
				for(int j = 0; j < tam; j++) {
					matriz[i][j] = NULL; //Mesma situacao, inicializacao de todas as celulas da matriz para previnir erros na funcao liberar em caso de falha de alocacao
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
				if(matriz[i][j] != NULL) {
					while(matriz[i][j]->topo != NULL) {
						Elemento* aux = matriz[i][j]->topo;
						matriz[i][j]->topo = matriz[i][j]->topo->prox;
						free(aux);
					}
					free(matriz[i][j]);
				}
			}
			free(matriz[i]);
		}
	}
	free(matriz);
};
