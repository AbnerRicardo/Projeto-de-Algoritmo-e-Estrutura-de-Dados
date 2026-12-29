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
		for(int i = 0; i < tam; i++) {
			matriz[i] = NULL; //Inicializa como null todas as linhas pq se alguma alocacao falhar e a funcao liberar() for chamada, ocorrera um erro. EX: matriz[2] falhou entao matriz[2] = NULL, mas o tamanho = 4, entao matriz[3] = indeterminado;
		}
		for(int i = 0; i < tam; i++) {
			matriz[i] = (Pilha**)malloc(tam*sizeof(Pilha*));
		}
		for(int i = 0; i < tam; i++) {
			if(matriz[i] != NULL) {
				for(int j = 0; j < tam; j++) {
					matriz[i][j] = NULL; //Mesma situacao, inicializacao de todas as celulas da matriz(menos de alguma linha que nao foi devidamente inicializada) para previnir erros na funcao liberar em caso de falha de alocacao;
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
						printf("Erro na alocação do tabuleiro\n");
						return NULL;
					}
				}
			} else {
				liberar(matriz, tam);
				printf("Erro na alocação do tabuleiro\n");
				return NULL;
			}
		}
	}
	if(matriz == NULL) printf("Erro na alocação do tabuleiro\n");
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

int empilhar(Pilha *p1, Pilha *p2) { //p1 empilha em p2
	if(p1 == NULL || p1->topo == NULL || p2 == NULL || p2->topo == NULL) {
		printf("Nao foi possivel empilhar pois uma das casas esta vazia");
		return 0;
	} else if (p1->qtd < p2->qtd) {
		printf("Nao foi possivel empilhar pois p1 e menor do que p2");
		return 0;
	} else {
		Elemento *aux2 = NULL;
		Elemento *aux1 = p1->topo;
		while(p1->qtd != 0) {
			if(p1->qtd == 1) {
				aux1->prox = p2->topo;
				p2->topo = aux1;
				p1->qtd--;
				p2->qtd++;
				p1->topo = NULL;
			} else if(aux1->prox == NULL) {
				aux1->prox = p2->topo;
				p2->topo = aux1;
				aux2->prox = NULL;
				p1->qtd--;
				p2->qtd++;
				aux1 = p1->topo;
				aux2 = NULL;
			} else {
				aux2 = aux1;
				aux1 = aux1->prox;
			}
		}
		return 1;
	}
};
