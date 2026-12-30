#include <iostream>
#include "header.h"
/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main(int argc, char** argv) {
	srand((unsigned int)time(NULL));

    Pilha ***tabu;
    int t, pyr;
    tabu == NULL;

    printf("Qual o tamanho do tabuleiro: 5x5, 6x6, 7x7, 8x8, 9x9, 10x10? [ESCOLHA: 5, 6, 7, 8, 9, 10]: ") ;
    scanf("%d", &t );
    printf("\n");
    tabu = criar(t);

    printf("Quantos jogadores: 2, 3, 4? ");
    scanf("%d%*c", &pyr);
    Distribuir(tabu,t,pyr);
    
    int jogador = 1;
    int check = 0;
	do {
		Imprimir_tabuleiro(tabu , t);
		printf("\n");
		if(jogador == 1) printf("Rodada do jogador %d VERMELHO", jogador);
		if(jogador == 2) printf("Rodada do jogador %d CIANO", jogador);
		if(jogador == 3) printf("Rodada do jogador %d VERDE", jogador);
		if(jogador == 4) printf("Rodada do jogador %d AMARELO", jogador);
		if(jogadaValida(jogador, tabu, t)) {
			int check2 = 1;
			do {
				if(check2 == 0) printf("\nVoce cometeu algum erro nas insercoes, insira novamente:\n");
				char casa1[10];
				char casa2[10];
				printf("\nInsira uma casa da sua cor para movimentar [EX: 1a/1A]: ");
				fgets(casa1, sizeof(casa1), stdin);
					casa1[strcspn(casa1, "\n")] = '\0';
				printf("\nInsira uma casa ao seu redor que seja menor ou igual a sua: ");
				fgets(casa2, sizeof(casa2), stdin);
				casa2[strcspn(casa2, "\n")] = '\0';
				check2 = empilhamentoValido(casa1, casa2, tabu, t, jogador);
			} while (check2 == 0);
		} else {
			printf("\nVoce nao possui jogadas validas, vez passada para o proximo jogador\n");
		}
		if(jogador < pyr) jogador++;
		else if (jogador == pyr) jogador = 1;
		for(int i = 1; i <= pyr; i++) {
			if(jogadaValida(i, tabu, t) == 0) check++;
		}
		if(check == pyr) {
			Imprimir_tabuleiro(tabu , t);
			check = 1;
		} else check = 0;
	} while (check == 0);
	printf("\nFim de jogo\n");
    
	return 0;
}
