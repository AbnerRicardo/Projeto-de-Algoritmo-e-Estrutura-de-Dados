#include "header.h"

int main(){
    //necessário para ocorrer sorteios diferentes na distribuição das casas
    srand((unsigned int)time(NULL));

    int t = 0;
    int pyr = 0;
    Tabuleiro *tabu = NULL;

    printf("Qual o tamanho do tabuleiro: 5x5, 6x6, 7x7, 8x8, 9x9, 10x10? [ESCOLHA: 5, 6, 7, 8, 9, 10]: ");
    if (scanf("%d", &t) != 1 || t < 5 || t > 10) {
        printf("Tamanho invalido.\n");
        return 1;
    }

    tabu = Criar(t);
    if (tabu == NULL) {
        printf("Erro ao criar o tabuleiro.\n");
        return 1;
    }

    printf("Quantos jogadores: 2, 3, 4? ");
    if (scanf("%d%*c", &pyr) != 1 || pyr < 2 || pyr > 4) {
        printf("Quantidade de jogadores invalida.\n");
        Liberar(tabu, t);
        return 1;
    }

    if (Distribuir(tabu, t, pyr) == 0) {
        printf("Erro ao distribuir pecas.\n");
        Liberar(tabu, t);
        return 1;
    }

    int jogador = 1;
    int fim = 0;

    do {
        Imprimir_tabuleiro(tabu, t);
        printf("\n");

        if (jogador == 1) printf("Rodada do jogador %d VERMELHO\n", jogador);
        else if (jogador == 2) printf("Rodada do jogador %d CIANO\n", jogador);
        else if (jogador == 3) printf("Rodada do jogador %d VERDE\n", jogador);
        else if (jogador == 4) printf("Rodada do jogador %d AMARELO\n", jogador);

        if (jogadaValida(jogador, tabu, t) == 1) {
            int check2;
            check2 = 1;
            do {
                if (check2 == 0) {
                    printf("\nErro, insira novamente:\n");
                }

                char casa1[10];
                char casa2[10];

                printf("\nInsira uma casa da sua cor para mover: ");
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

        if (jogador < pyr){
           jogador++;
        }
        else{
           jogador = 1;
        }

        fim = FimdeJogo(tabu, pyr, t);
        if (fim == -1) {
            printf("\nErro ao verificar fim de jogo.\n");
            break;
        }
    } while (fim == 0);

    if (fim == 1) {
        Imprimir_tabuleiro(tabu, t);
        printf("\nFim de jogo\n");
    }

    empilharFim(tabu,pyr,t);

    Liberar(tabu,t);

    return 0;
}
