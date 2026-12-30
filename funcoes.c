#include "header.h"

typedef enum {
    COR_VERMELHA = 1,
    COR_AZUL,
    COR_VERDE,
    COR_AMARELA
} Cor;

struct elemento {
	Cor cor;
	struct elemento *prox;
};

typedef struct elemento Elemento;

struct pilha {
	Elemento *topo;
	int qtd;
	int val;
};

typedef struct {
    int linha;
    int coluna;
} Coordenada;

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
						matriz[i][j]->val = 1;
					} else {
						liberar(matriz, tam);
						printf("\nErro na alocação do tabuleiro\n");
						return NULL;
					}
				}
			} else {
				liberar(matriz, tam);
				printf("\nErro na alocação do tabuleiro\n");
				return NULL;
			}
		}
	}
	if(matriz == NULL) printf("\nErro na alocação do tabuleiro\n");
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
	if(p1 == NULL || p2 == NULL) {
		printf("\nErro\n");
		return 0;
	} else if(p1->topo == NULL || p2->topo == NULL) {
		printf("\nNao foi possivel empilhar pois uma das casas esta vazia\n");
		return 0;
	} else if (p1->qtd < p2->qtd) {
		printf("\nNao foi possivel empilhar pois p1 e menor do que p2\n");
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
				p1->val = 0;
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

int *traduzPos(char *casa) {
	int *pos = (int*)malloc(2*sizeof(int));
	if(pos != NULL){
		if(strcmp(casa, "1a") == 0 || strcmp(casa, "1A") == 0) {pos[0] = 0; pos[1] = 0; return pos;}
		if(strcmp(casa, "1b") == 0 || strcmp(casa, "1B") == 0) {pos[0] = 0; pos[1] = 1; return pos;}
		if(strcmp(casa, "1c") == 0 || strcmp(casa, "1C") == 0) {pos[0] = 0; pos[1] = 2; return pos;}
		if(strcmp(casa, "1d") == 0 || strcmp(casa, "1D") == 0) {pos[0] = 0; pos[1] = 3; return pos;}
		if(strcmp(casa, "1e") == 0 || strcmp(casa, "1E") == 0) {pos[0] = 0; pos[1] = 4; return pos;}
		if(strcmp(casa, "1f") == 0 || strcmp(casa, "1F") == 0) {pos[0] = 0; pos[1] = 5; return pos;}
		if(strcmp(casa, "1g") == 0 || strcmp(casa, "1G") == 0) {pos[0] = 0; pos[1] = 6; return pos;}
		if(strcmp(casa, "1h") == 0 || strcmp(casa, "1H") == 0) {pos[0] = 0; pos[1] = 7; return pos;}
		if(strcmp(casa, "1i") == 0 || strcmp(casa, "1I") == 0) {pos[0] = 0; pos[1] = 8; return pos;}
		if(strcmp(casa, "1j") == 0 || strcmp(casa, "1J") == 0) {pos[0] = 0; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "2a") == 0 || strcmp(casa, "2A") == 0) {pos[0] = 1; pos[1] = 0; return pos;}
		if(strcmp(casa, "2b") == 0 || strcmp(casa, "2B") == 0) {pos[0] = 1; pos[1] = 1; return pos;}
		if(strcmp(casa, "2c") == 0 || strcmp(casa, "2C") == 0) {pos[0] = 1; pos[1] = 2; return pos;}
		if(strcmp(casa, "2d") == 0 || strcmp(casa, "2D") == 0) {pos[0] = 1; pos[1] = 3; return pos;}
		if(strcmp(casa, "2e") == 0 || strcmp(casa, "2E") == 0) {pos[0] = 1; pos[1] = 4; return pos;}
		if(strcmp(casa, "2f") == 0 || strcmp(casa, "2F") == 0) {pos[0] = 1; pos[1] = 5; return pos;}
		if(strcmp(casa, "2g") == 0 || strcmp(casa, "2G") == 0) {pos[0] = 1; pos[1] = 6; return pos;}
		if(strcmp(casa, "2h") == 0 || strcmp(casa, "2H") == 0) {pos[0] = 1; pos[1] = 7; return pos;}
		if(strcmp(casa, "2i") == 0 || strcmp(casa, "2I") == 0) {pos[0] = 1; pos[1] = 8; return pos;}
		if(strcmp(casa, "2j") == 0 || strcmp(casa, "2J") == 0) {pos[0] = 1; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "3a") == 0 || strcmp(casa, "3A") == 0) {pos[0] = 2; pos[1] = 0; return pos;}
		if(strcmp(casa, "3b") == 0 || strcmp(casa, "3B") == 0) {pos[0] = 2; pos[1] = 1; return pos;}
		if(strcmp(casa, "3c") == 0 || strcmp(casa, "3C") == 0) {pos[0] = 2; pos[1] = 2; return pos;}
		if(strcmp(casa, "3d") == 0 || strcmp(casa, "3D") == 0) {pos[0] = 2; pos[1] = 3; return pos;}
		if(strcmp(casa, "3e") == 0 || strcmp(casa, "3E") == 0) {pos[0] = 2; pos[1] = 4; return pos;}
		if(strcmp(casa, "3f") == 0 || strcmp(casa, "3F") == 0) {pos[0] = 2; pos[1] = 5; return pos;}
		if(strcmp(casa, "3g") == 0 || strcmp(casa, "3G") == 0) {pos[0] = 2; pos[1] = 6; return pos;}
		if(strcmp(casa, "3h") == 0 || strcmp(casa, "3H") == 0) {pos[0] = 2; pos[1] = 7; return pos;}
		if(strcmp(casa, "3i") == 0 || strcmp(casa, "3I") == 0) {pos[0] = 2; pos[1] = 8; return pos;}
		if(strcmp(casa, "3j") == 0 || strcmp(casa, "3J") == 0) {pos[0] = 2; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "4a") == 0 || strcmp(casa, "4A") == 0) {pos[0] = 3; pos[1] = 0; return pos;}
		if(strcmp(casa, "4b") == 0 || strcmp(casa, "4B") == 0) {pos[0] = 3; pos[1] = 1; return pos;}
		if(strcmp(casa, "4c") == 0 || strcmp(casa, "4C") == 0) {pos[0] = 3; pos[1] = 2; return pos;}
		if(strcmp(casa, "4d") == 0 || strcmp(casa, "4D") == 0) {pos[0] = 3; pos[1] = 3; return pos;}
		if(strcmp(casa, "4e") == 0 || strcmp(casa, "4E") == 0) {pos[0] = 3; pos[1] = 4; return pos;}
		if(strcmp(casa, "4f") == 0 || strcmp(casa, "4F") == 0) {pos[0] = 3; pos[1] = 5; return pos;}
		if(strcmp(casa, "4g") == 0 || strcmp(casa, "4G") == 0) {pos[0] = 3; pos[1] = 6; return pos;}
		if(strcmp(casa, "4h") == 0 || strcmp(casa, "4H") == 0) {pos[0] = 3; pos[1] = 7; return pos;}
		if(strcmp(casa, "4i") == 0 || strcmp(casa, "4I") == 0) {pos[0] = 3; pos[1] = 8; return pos;}
		if(strcmp(casa, "4j") == 0 || strcmp(casa, "4J") == 0) {pos[0] = 3; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "5a") == 0 || strcmp(casa, "5A") == 0) {pos[0] = 4; pos[1] = 0; return pos;}
		if(strcmp(casa, "5b") == 0 || strcmp(casa, "5B") == 0) {pos[0] = 4; pos[1] = 1; return pos;}
		if(strcmp(casa, "5c") == 0 || strcmp(casa, "5C") == 0) {pos[0] = 4; pos[1] = 2; return pos;}
		if(strcmp(casa, "5d") == 0 || strcmp(casa, "5D") == 0) {pos[0] = 4; pos[1] = 3; return pos;}
		if(strcmp(casa, "5e") == 0 || strcmp(casa, "5E") == 0) {pos[0] = 4; pos[1] = 4; return pos;}
		if(strcmp(casa, "5f") == 0 || strcmp(casa, "5F") == 0) {pos[0] = 4; pos[1] = 5; return pos;}
		if(strcmp(casa, "5g") == 0 || strcmp(casa, "5G") == 0) {pos[0] = 4; pos[1] = 6; return pos;}
		if(strcmp(casa, "5h") == 0 || strcmp(casa, "5H") == 0) {pos[0] = 4; pos[1] = 7; return pos;}
		if(strcmp(casa, "5i") == 0 || strcmp(casa, "5I") == 0) {pos[0] = 4; pos[1] = 8; return pos;}
		if(strcmp(casa, "5j") == 0 || strcmp(casa, "5J") == 0) {pos[0] = 4; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "6a") == 0 || strcmp(casa, "6A") == 0) {pos[0] = 5; pos[1] = 0; return pos;}
		if(strcmp(casa, "6b") == 0 || strcmp(casa, "6B") == 0) {pos[0] = 5; pos[1] = 1; return pos;}
		if(strcmp(casa, "6c") == 0 || strcmp(casa, "6C") == 0) {pos[0] = 5; pos[1] = 2; return pos;}
		if(strcmp(casa, "6d") == 0 || strcmp(casa, "6D") == 0) {pos[0] = 5; pos[1] = 3; return pos;}
		if(strcmp(casa, "6e") == 0 || strcmp(casa, "6E") == 0) {pos[0] = 5; pos[1] = 4; return pos;}
		if(strcmp(casa, "6f") == 0 || strcmp(casa, "6F") == 0) {pos[0] = 5; pos[1] = 5; return pos;}
		if(strcmp(casa, "6g") == 0 || strcmp(casa, "6G") == 0) {pos[0] = 5; pos[1] = 6; return pos;}
		if(strcmp(casa, "6h") == 0 || strcmp(casa, "6H") == 0) {pos[0] = 5; pos[1] = 7; return pos;}
		if(strcmp(casa, "6i") == 0 || strcmp(casa, "6I") == 0) {pos[0] = 5; pos[1] = 8; return pos;}
		if(strcmp(casa, "6j") == 0 || strcmp(casa, "6J") == 0) {pos[0] = 5; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "7a") == 0 || strcmp(casa, "7A") == 0) {pos[0] = 6; pos[1] = 0; return pos;}
		if(strcmp(casa, "7b") == 0 || strcmp(casa, "7B") == 0) {pos[0] = 6; pos[1] = 1; return pos;}
		if(strcmp(casa, "7c") == 0 || strcmp(casa, "7C") == 0) {pos[0] = 6; pos[1] = 2; return pos;}
		if(strcmp(casa, "7d") == 0 || strcmp(casa, "7D") == 0) {pos[0] = 6; pos[1] = 3; return pos;}
		if(strcmp(casa, "7e") == 0 || strcmp(casa, "7E") == 0) {pos[0] = 6; pos[1] = 4; return pos;}
		if(strcmp(casa, "7f") == 0 || strcmp(casa, "7F") == 0) {pos[0] = 6; pos[1] = 5; return pos;}
		if(strcmp(casa, "7g") == 0 || strcmp(casa, "7G") == 0) {pos[0] = 6; pos[1] = 6; return pos;}
		if(strcmp(casa, "7h") == 0 || strcmp(casa, "7H") == 0) {pos[0] = 6; pos[1] = 7; return pos;}
		if(strcmp(casa, "7i") == 0 || strcmp(casa, "7I") == 0) {pos[0] = 6; pos[1] = 8; return pos;}
		if(strcmp(casa, "7j") == 0 || strcmp(casa, "7J") == 0) {pos[0] = 6; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "8a") == 0 || strcmp(casa, "8A") == 0) {pos[0] = 7; pos[1] = 0; return pos;}
		if(strcmp(casa, "8b") == 0 || strcmp(casa, "8B") == 0) {pos[0] = 7; pos[1] = 1; return pos;}
		if(strcmp(casa, "8c") == 0 || strcmp(casa, "8C") == 0) {pos[0] = 7; pos[1] = 2; return pos;}
		if(strcmp(casa, "8d") == 0 || strcmp(casa, "8D") == 0) {pos[0] = 7; pos[1] = 3; return pos;}
		if(strcmp(casa, "8e") == 0 || strcmp(casa, "8E") == 0) {pos[0] = 7; pos[1] = 4; return pos;}
		if(strcmp(casa, "8f") == 0 || strcmp(casa, "8F") == 0) {pos[0] = 7; pos[1] = 5; return pos;}
		if(strcmp(casa, "8g") == 0 || strcmp(casa, "8G") == 0) {pos[0] = 7; pos[1] = 6; return pos;}
		if(strcmp(casa, "8h") == 0 || strcmp(casa, "8H") == 0) {pos[0] = 7; pos[1] = 7; return pos;}
		if(strcmp(casa, "8i") == 0 || strcmp(casa, "8I") == 0) {pos[0] = 7; pos[1] = 8; return pos;}
		if(strcmp(casa, "8j") == 0 || strcmp(casa, "8J") == 0) {pos[0] = 7; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "9a") == 0 || strcmp(casa, "9A") == 0) {pos[0] = 8; pos[1] = 0; return pos;}
		if(strcmp(casa, "9b") == 0 || strcmp(casa, "9B") == 0) {pos[0] = 8; pos[1] = 1; return pos;}
		if(strcmp(casa, "9c") == 0 || strcmp(casa, "9C") == 0) {pos[0] = 8; pos[1] = 2; return pos;}
		if(strcmp(casa, "9d") == 0 || strcmp(casa, "9D") == 0) {pos[0] = 8; pos[1] = 3; return pos;}
		if(strcmp(casa, "9e") == 0 || strcmp(casa, "9E") == 0) {pos[0] = 8; pos[1] = 4; return pos;}
		if(strcmp(casa, "9f") == 0 || strcmp(casa, "9F") == 0) {pos[0] = 8; pos[1] = 5; return pos;}
		if(strcmp(casa, "9g") == 0 || strcmp(casa, "9G") == 0) {pos[0] = 8; pos[1] = 6; return pos;}
		if(strcmp(casa, "9h") == 0 || strcmp(casa, "9H") == 0) {pos[0] = 8; pos[1] = 7; return pos;}
		if(strcmp(casa, "9i") == 0 || strcmp(casa, "9I") == 0) {pos[0] = 8; pos[1] = 8; return pos;}
		if(strcmp(casa, "9j") == 0 || strcmp(casa, "9J") == 0) {pos[0] = 8; pos[1] = 9; return pos;}
		
		if(strcmp(casa, "10a") == 0 || strcmp(casa, "10A") == 0) {pos[0] = 9; pos[1] = 0; return pos;}
		if(strcmp(casa, "10b") == 0 || strcmp(casa, "10B") == 0) {pos[0] = 9; pos[1] = 1; return pos;}
		if(strcmp(casa, "10c") == 0 || strcmp(casa, "10C") == 0) {pos[0] = 9; pos[1] = 2; return pos;}
		if(strcmp(casa, "10d") == 0 || strcmp(casa, "10D") == 0) {pos[0] = 9; pos[1] = 3; return pos;}
		if(strcmp(casa, "10e") == 0 || strcmp(casa, "10E") == 0) {pos[0] = 9; pos[1] = 4; return pos;}
		if(strcmp(casa, "10f") == 0 || strcmp(casa, "10F") == 0) {pos[0] = 9; pos[1] = 5; return pos;}
		if(strcmp(casa, "10g") == 0 || strcmp(casa, "10G") == 0) {pos[0] = 9; pos[1] = 6; return pos;}
		if(strcmp(casa, "10h") == 0 || strcmp(casa, "10H") == 0) {pos[0] = 9; pos[1] = 7; return pos;}
		if(strcmp(casa, "10i") == 0 || strcmp(casa, "10I") == 0) {pos[0] = 9; pos[1] = 8; return pos;}
		if(strcmp(casa, "10j") == 0 || strcmp(casa, "10J") == 0) {pos[0] = 9; pos[1] = 9; return pos;}
	}
	free(pos);
	return NULL;
};

int empilhamentoValido(char *casa1, char *casa2, Pilha ***matriz, int tam, int jogador) {
	int* aux1 = traduzPos(casa1);
	int* aux2 = traduzPos(casa2);
	if(aux1 == NULL || aux2 == NULL) {printf("\nErro\n"); free(aux1); free(aux2); return 0;}
	if(aux1[0] >= tam ||aux1[1] >= tam || aux2[0] >= tam ||aux2[1] >= tam) {printf("\nEssa casa nao existe!\n"); free(aux1); free(aux2); return 0;}
	if(matriz[aux1[0]][aux1[1]]->topo != NULL && matriz[aux1[0]][aux1[1]]->topo->cor == jogador) {
		if(0 <= (aux1[0]-1) && tam > (aux1[0]-1) && 0 <= aux1[1] && tam > aux1[1]) { //Cima
			if((aux1[0]-1) == aux2[0] && aux1[1] == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= (aux1[0]+1) && tam > (aux1[0]+1) && 0 <= aux1[1] && tam > aux1[1]) { //Baixo
			if((aux1[0]+1) == aux2[0] && aux1[1] == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= aux1[0] && tam > aux1[0] && 0 <= (aux1[1]-1) && tam > (aux1[1]-1)) { //Esquerda
			if(aux1[0] == aux2[0] && (aux1[1]-1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= aux1[0] && tam > aux1[0] && 0 <= (aux1[1]+1) && tam > (aux1[1]+1)) { //Direita
			if(aux1[0] == aux2[0] && (aux1[1]+1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= (aux1[0]-1) && tam > (aux1[0]-1) && 0 <= (aux1[1]-1) && tam > (aux1[1]-1)) { //cimaEsq
			if((aux1[0]-1) == aux2[0] && (aux1[1]-1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= (aux1[0]-1) && tam > (aux1[0]-1) && 0 <= (aux1[1]+1) && tam > (aux1[1]+1)) { //cimaDir
			if((aux1[0]-1) == aux2[0] && (aux1[1]+1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= (aux1[0]+1) && tam > (aux1[0]+1) && 0 <= (aux1[1]-1) && tam > (aux1[1]-1)) { //baixoEsq
			if((aux1[0]+1) == aux2[0] && (aux1[1]-1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
		if(0 <= (aux1[0]+1) && tam > (aux1[0]+1) && 0 <= (aux1[1]+1) && tam > (aux1[1]+1)) { //baixoDir
			if((aux1[0]+1) == aux2[0] && (aux1[1]+1) == aux2[1]) {int aux1_1, aux1_2, aux2_1, aux2_2; aux1_1 = aux1[0]; aux1_2 = aux1[1];
			aux2_1 = aux2[0]; aux2_2 = aux2[1]; free(aux1); free(aux2); return empilhar(matriz[aux1_1][aux1_2], matriz[aux2_1][aux2_2]);}
		};
	} else if(matriz[aux1[0]][aux1[1]]->val != 1) {
		printf("\nA casa selecionada esta vazia\n");
	} else {
		printf("\nA cor selecionada nao e sua\n");
	}
	printf("\nA posicao selecionada nao esta do lado/diagonal da sua casa\n");
	free(aux1);
	free(aux2);
	return 0;
};

//CODIGO DE ABNER-------------------------------------------------------------------------------------------------------------------------------------------

int Distri_casas(Pilha ***p, int t, int pyr){
    //contando as casas que são válidaas
    Coordenada *cord;
    int i, j, qtdv;
    //crio um vetor de pior caso, onde todas casas são jogáveis
    cord = (Coordenada*)malloc(sizeof(Coordenada)*t*t);
    if(cord == NULL){
        return 0;
    }
    //qtd indica o máximo de casas que vão ser jogadas
    qtdv = 0;
    for(i=0; i<t; i++){
        for(j=0; j<t; j++){
            //sempre que tiver alguem a mais válido, eu incremento qtd e atribuo a um índice.
            if(p[i][j]->val == 1){
                cord[qtdv].linha = i;
                cord[qtdv].coluna = j;
                qtdv++;
            }
        }
    }
    if(qtdv <= 0){
        printf("\nErro na quantidade de elementos validos.\n");
        free(cord);
        return 0;
    }
    //agora, vou sorteando as posições e trocando de lugar para gerar aleatoriedade
    Coordenada aux;
    for(i = qtdv-1 ; i>0 ; i--){
        //i + 1 para sortear até a quantidade certa, se for somente i sorteia a quantidade válida - 1
        j = rand() % (i+1) ;
        //sorteando algum indice, e trocando de lugar com o atual i
        aux = cord[i];
        cord[i] = cord[j];
        cord[j] = aux;
    }
    //se o tabuleiro for realmente divisivel entre os jogadores em questão:
    if(qtdv % pyr == 0){
        //aqui vamos atribuir as cores para as peças válidas
        int p_pyr;
        p_pyr = qtdv / pyr;
        for(i=0; i<qtdv; i++){
            //atribuindo um bloco inteiro de cores para um jogador, depois o outro.
            Cor cor_atual = (Cor)((i/p_pyr)+1);
            //iniciando a alocação de elementos
            Elemento *novo;
            novo = (Elemento *)malloc(sizeof(Elemento));
            if (novo == NULL) {
                printf("\nErro ao alocar Elemento\n");
                free(cord);
                return 0;
            }
            //percorrendo o vetor e adicionando os elementos reorganizados juntamente com a cor.
            int l, c;
            l = cord[i].linha;
            c = cord[i].coluna;
            novo->cor = cor_atual;
            novo->prox = p[l][c]->topo;
            p[l][c]->topo = novo;
            p[l][c]->qtd++;
        }
        free(cord);
        return 1;
    }else{
        printf("\nErro\n");
        free(cord);
        return 0;

    }
}

int caso1(Pilha ***p, int t, int pyr){
    //liberando os cantos
    p[t-1][t-1]->val = 0;
    p[0][0]->val = 0;
    p[0][t-1]->val = 0;
    p[t-1][0]->val = 0;
    return Distri_casas(p,t,pyr);
}

int caso2(Pilha ***p, int t, int pyr){
    //4 cantos e meio.
    int op;
    p[t-1][t-1]->val = 0;
    p[0][0]->val = 0;
    p[0][t-1]->val = 0;
    p[t-1][0]->val = 0;
    //meio
    op = (t/2);
    p[op][op]->val = 0;
    return Distri_casas(p,t,pyr);
}

int caso3(Pilha ***p, int t, int pyr){
    //4 cantos, meio e diagonais.
    int op;
    p[t-1][t-1]->val = 0;
    p[0][0]->val = 0;
    p[0][t-1]->val = 0;
    p[t-1][0]->val = 0;
    //meio
    op = t/2;
    p[op][op]->val = 0;
    //diagonal de cima esquerda
    p[op-1][op-1]->val = 0;
    //diagonal de cima direita
    p[op-1][op+1]->val = 0;
    //diagonal de baixo esquerda
    p[op+1][op-1]->val = 0;
    //diagonal de baixo direita
    p[op+1][op+1]->val = 0;
    return Distri_casas(p,t,pyr);
}

int caso4(Pilha ***p, int t, int pyr){
    //caso especial do 6x6 com 3 jogadores.
    p[t-1][t-1]->val = 0;
    p[0][0]->val = 0;
    p[0][t-1]->val = 0;
    p[t-1][0]->val = 0;
    //diagonal direita em cima
    p[1][t-2]->val = 0;
    //diagonal esquerda em baixo
    p[t-2][1]->val = 0;
    return Distri_casas(p,t,pyr);
}

int Distribuir(Pilha ***p , int t, int pyr){
    if (t < 5 || t > 10){
        return 0;
    }
    if(p == NULL || pyr <= 0){
        return 0;
    }else{
        int exp;
        if(t%2 != 0){
            exp = ((t*t)-4)%pyr;
            if(exp == 0){
                return caso1(p,t,pyr);
            }
            exp = ((t*t)-5)%pyr;
            if(exp == 0){
                return caso2(p,t,pyr);
            }
            exp = ((t*t)-9)%pyr;
            if(exp == 0){
                return caso3(p,t,pyr);
            }
        }else if(t%2 == 0){
            exp = ((t*t)-4)%pyr;
            if(exp == 0){
                return caso1(p,t,pyr);
            }else{
                return caso4(p,t,pyr);
            }
        }else{
            return 0;
        }
    }
    return 0;
}

int Imprimir_tabuleiro(Pilha ***p , int t){
    if(p == NULL){
        return 0;
    }
    if (t < 5 || t > 10){
        return 0;
    }
    int i, j, k = 1;
    char l[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};
    //rodando pelo tabuleiro
    printf("\n");
    for(int m = 0; m < t; m++) {
    	printf("  %c", l[m]);
	}
	printf("\n");
    for(i=0; i<t; i++){
    	printf("%d", k);
        for(j=0; j<t; j++){
            //verificando se é valido
            if(p[i][j]->val == 1){
                //encontrando a cor para print
                Elemento *aux;
                aux = p[i][j]->topo;
                if(aux == NULL){
                    printf("\nTopo invalido\n");
                    return 0;
                }
                if(aux->cor == 1 ){
                    printf("%s[%d]%s", NEGRITO_VERMELHO, p[i][j]->qtd, RESET );
                }else if(aux->cor == 2){
                        printf("%s[%d]%s", NEGRITO_CIANO, p[i][j]->qtd, RESET );
                }else if(aux->cor == 3){
                        printf("%s[%d]%s", NEGRITO_VERDE, p[i][j]->qtd, RESET );
                }else if(aux->cor == 4){
                        printf("%s[%d]%s", NEGRITO_AMARELO, p[i][j]->qtd, RESET );
                }
            }else if(p[i][j]->val == 0){
                printf("[_]");
            }
        }
        k++;
        printf("\n");
    }
    return 1;
}

//----------------------------------------------------------------------------------------------------------------------------------------
int jogadaValida(int jogador, Pilha ***p, int tam) {
	for(int i = 0; i < tam; i++) {
		for(int j = 0; j < tam; j++) {
			if(p[i][j]->topo != NULL && p[i][j]->topo->cor == jogador) {
				if(0 <= i+1 && tam > i+1 && 0 <= j && tam > j) { //baixo
					if(p[i+1][j]->topo != NULL && p[i+1][j]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i && tam > i && 0 <= j-1 && tam > j-1) { //esquerda
					if(p[i][j-1]->topo != NULL && p[i][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i && tam > i && 0 <= j+1 && tam > j+1) { //direita
					if(p[i][j+1]->topo != NULL && p[i][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i+1 && tam > i+1 && 0 <= j+1 && tam > j+1) { //baixoDir
					if(p[i+1][j+1]->topo != NULL && p[i+1][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i+1 && tam > i+1 && 0 <= j-1 && tam > j-1) { //baixoEsq
					if(p[i+1][j-1]->topo != NULL && p[i+1][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i-1 && tam > i-1 && 0 <= j && tam > j) { //cima
					if(p[i-1][j]->topo != NULL && p[i-1][j]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i-1 && tam > i-1 && 0 <= j+1 && tam > j+1) { //cimaDir
					if(p[i-1][j+1]->topo != NULL && p[i-1][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
				if(0 <= i-1 && tam > i-1 && 0 <= j-1 && tam > j-1) { //cimaEsq
					if(p[i-1][j-1]->topo != NULL && p[i-1][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
			}
		}
	}
	return 0;
};
