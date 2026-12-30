#include "header.h"

typedef enum {

    COR_VERMELHA = 1,
    COR_AZUL,
    COR_VERDE,
    COR_AMARELA

} Cor;

struct elemento{

    Cor cor;
    struct elemento *prox;

};


struct descritor{

    int qtd;
    struct elemento *topo;
    int val;

};

typedef struct {
    int linha;
    int coluna;
} Coordenada;

typedef struct elemento Elemento;


//conhecendo funções auxiliares

int caso1(Tabuleiro * , int , int );
int caso2(Tabuleiro * , int , int );
int caso3(Tabuleiro * , int , int );
int caso4(Tabuleiro * , int , int );
int Distri_casas(Tabuleiro * , int , int );

//fim das funções auxiliares

Tabuleiro * Criar(int t){

    Tabuleiro *p;
    int i, j, save, save1, save2;
    //criando vetor de linhas do tabuleireio
    p = (Tabuleiro *)malloc(sizeof(Tabuleiro)*t);
    if(p != NULL){
        //alocando as colunas
        for(i=0; i<t; i++){
            p[i] = (Descritor **)malloc(sizeof(Descritor *)*t);
            //se der erro na criaação da linha:
            if(p[i] == NULL){
                printf("\nErro ao alocar linha");
                save = i;
                //vai liberando até a linha que deu erro.
                for(i=0; i<save; i++){
                    free(p[i]);
                }
                free(p);
                return NULL;
            }
            //se não deu erro, segue normalmente.

        }
        //alocando cada casa do tabuleiro:
        for(i=0; i<t; i++){
            for(j=0; j<t; j++){
               //alocando no formato do descritor, que vai conter o topo das pilhas.
               p[i][j] = (Descritor *)malloc(sizeof(Descritor));
               //se deu erro na alocação do descritor:
               if(p[i][j] == NULL){
                    printf("\nERRO ao inicializar Descritor da casa");
                    //salvo a linha e coluna que deu erro(para ir liberando).
                    save1 = i;
                    save2 = j;

                    //libero até a linha anterior da que deu o erro.
                    for(i=0; i<save1; i++){
                        for(j=0; j<t; j++){
                            free(p[i][j]);
                        }
                    }
                    //agora, libero a linha que deu erro até uma casa antes da casa que deu erro, pois a que deu erro já é null
                    for(j=0; j<save2; j++){
                        free(p[save1][j]);
                    }
                    //libera o vetor de colunas de cada linha
                    for(i=0; i<t; i++){
                        free(p[i]);
                    }
                    //libero o tabuleiro
                    free(p);


                   return NULL;
               }
            }
        }
        //se não der nenhum erro, inicializo cada casa:
        for(i=0; i<t; i++){
            for(j=0; j<t; j++){
               p[i][j]->qtd = 0;
               p[i][j]->topo = NULL;
               p[i][j]->val = 1;
               //zero quantidade, nenhum elemento no topo, val significa sua validade, se é uma casa jogável ou não.
            }
        }
        //devolvo o tabuleiro se der tudo certo
        return p;
    }
    //se deu erro, devolvo NULL
    printf("\nErro ao criar tabuleiro!");
    return NULL;

}



int Liberar(Tabuleiro * p , int t){

    if(p == NULL){
        return 0;
    }

    int i, j;

    for(i=0; i<t; i++){

        while(i < t && p[i] == NULL){
            i++;
        }

        if(i >= t){
            break;
        }

        for(j=0; j<t; j++){

            LiberarPilha(p[i][j]);

        }

    }

    for(i=0; i<t; i++){
       free(p[i]);
    }

    free(p);

    return 1;

}

int LiberarPilha(Descritor *d){


    if(d == NULL){
        return 0;
    }

    Elemento *aux, *prox;

    aux = d->topo;
    while(aux != NULL){

        prox = aux->prox;
        free(aux);
        aux = prox;
    }

    free(d);

    return 1;

}

int Distribuir(Tabuleiro *p , int t, int pyr){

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

int caso1(Tabuleiro *p, int t, int pyr){

    //liberando os cantos

    p[t-1][t-1]->val = 0;

    p[0][0]->val = 0;

    p[0][t-1]->val = 0;

    p[t-1][0]->val = 0;


    return Distri_casas(p,t,pyr);
}

int caso2(Tabuleiro *p, int t, int pyr){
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

int caso3(Tabuleiro *p, int t, int pyr){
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

int caso4(Tabuleiro *p, int t, int pyr){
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

int Distri_casas(Tabuleiro *p, int t, int pyr){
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
        printf("Erro na quantidade de elementos validos.");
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
                printf("\nErro ao alocar Elemento");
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

        printf("\nErro");
        free(cord);
        return 0;

    }

}


int Imprimir_tabuleiro(Tabuleiro *p , int t){

    if(p == NULL){
        return 0;
    }

    if (t < 5 || t > 10){
        return 0;
    }

    int i, j;

    //rodando pelo tabuleiro
    printf("\n");
    for(i=0; i<t; i++){
        for(j=0; j<t; j++){
            //verificando se é valido
            if(p[i][j]->val == 1){
                //encontrando a cor para print
                Elemento *aux;
                aux = p[i][j]->topo;
                if(aux == NULL){

                    printf("Topo invalido\n");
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
        printf("\n");
    }


    return 1;

}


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
}


int empilhamentoValido(char *casa1, char *casa2, Tabuleiro *matriz, int tam, int jogador) {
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


int empilhar(Descritor *p1, Descritor *p2) { //p1 empilha em p2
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
}

int jogadaValida(int jogador, Tabuleiro *p, int tam) {
	if (p == NULL || tam <= 0){
        return 0;
	}


	for (int i = 0; i < tam; i++) {
		for (int j = 0; j < tam; j++) {
			if (p[i][j] != NULL && p[i][j]->val != 0 && p[i][j]->topo != NULL && p[i][j]->topo->cor == jogador) {
				if (0 <= i+1 && tam > i+1 && 0 <= j && tam > j) { //baixo
					if (p[i+1][j] != NULL && p[i+1][j]->val != 0 && p[i+1][j]->topo != NULL && p[i+1][j]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i && tam > i && 0 <= j-1 && tam > j-1) { //esquerda
					if (p[i][j-1] != NULL && p[i][j-1]->val != 0 && p[i][j-1]->topo != NULL && p[i][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i && tam > i && 0 <= j+1 && tam > j+1) { //direita
					if (p[i][j+1] != NULL && p[i][j+1]->val != 0 && p[i][j+1]->topo != NULL && p[i][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i+1 && tam > i+1 && 0 <= j+1 && tam > j+1) { //baixoDir
					if (p[i+1][j+1] != NULL && p[i+1][j+1]->val != 0 && p[i+1][j+1]->topo != NULL && p[i+1][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i+1 && tam > i+1 && 0 <= j-1 && tam > j-1) { //baixoEsq
					if (p[i+1][j-1] != NULL && p[i+1][j-1]->val != 0 && p[i+1][j-1]->topo != NULL && p[i+1][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i-1 && tam > i-1 && 0 <= j && tam > j) { //cima
					if (p[i-1][j] != NULL && p[i-1][j]->val != 0 && p[i-1][j]->topo != NULL && p[i-1][j]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i-1 && tam > i-1 && 0 <= j-1 && tam > j-1) { //cimaEsq
					if (p[i-1][j-1] != NULL && p[i-1][j-1]->val != 0 && p[i-1][j-1]->topo != NULL && p[i-1][j-1]->qtd <= p[i][j]->qtd) return 1;
				}
				if (0 <= i-1 && tam > i-1 && 0 <= j+1 && tam > j+1) { //cimaDir
					if (p[i-1][j+1] != NULL && p[i-1][j+1]->val != 0 && p[i-1][j+1]->topo != NULL && p[i-1][j+1]->qtd <= p[i][j]->qtd) return 1;
				}
			}
		}
	}
	return 0;
}


int FimdeJogo(Tabuleiro *p, int pyr, int t){

    if(p == NULL){
        return -1;

    }

    if(pyr <= 0){
        return -1;

    }

    int test, i;
    //percorro cada jogador verificando se tem jogadas validas
    for(i=1; i<=pyr; i++){

        test = jogadaValida(i,p,t);

        if(test == 1){
            return 0;
        }

    }


    return 1;


}

int empilharAux(Descritor *orig, Descritor *pFim){
    //função de empilhar auxiliar para empilhar no final.
    if (orig == NULL || pFim == NULL || orig->topo == NULL) {
        return 0;
    }
    //crio uma pilha alternativa para não inverter a ordem na hr
    Descritor *temp;
    Elemento *no;

    temp = (Descritor *)malloc(sizeof(Descritor));
    if(temp == NULL){
        return 0;
    }

    temp->topo = NULL;
    temp->qtd = 0;

    //vou empilhando os topos um por um na pilha temporaria
    while (orig->topo != NULL) {

        no = orig->topo;
        orig->topo = no->prox;

        no->prox = temp->topo;
        temp->topo = no;

        temp->qtd++;
        orig->qtd--;
    }
    //agora empilho na resultante
    while (temp->topo != NULL) {
        no = temp->topo;
        temp->topo = no->prox;

        no->prox = pFim->topo;
        pFim->topo = no;

        pFim->qtd++;
        temp->qtd--;
    }

    orig->val = 0;
    pFim->val = 1;

    free(temp);
    return 1;


}


int empilharFim(Tabuleiro *p, int pyr, int t){

    if(p == NULL || pyr <= 1 || pyr > 4 || t < 5 || t > 10){

        return 0;
    }


    int i, j, j1, k, teste, save;
    Descritor **pilhaFim;
    //crio descritores referente a quantidade de jogadores
    pilhaFim = (Descritor **)malloc(sizeof(Descritor*)*pyr);
    if(pilhaFim == NULL){
        return 0;
    }
    for(i=0; i<pyr; i++){
       pilhaFim[i] = (Descritor *)malloc(sizeof(Descritor));

       if(pilhaFim[i] == NULL){
            save = i;
            for(j=0; j<save; j++){
                free(pilhaFim[j]);
            }
            free(pilhaFim);
            return 0;
        }

       pilhaFim[i]->qtd = 0;
       pilhaFim[i]->topo = NULL;
       pilhaFim[i]->val = 1;
    }

    for(k=1; k<=pyr; k++){


        for(i=0; i<t; i++){
            for(j=0; j<t; j++){

                    if(p[i][j] != NULL && p[i][j]->val != 0 && p[i][j]->topo != NULL && p[i][j]->topo->cor == k ){
                            //percorrendo o tabuleiro e empilhando as pilhas do jogador k no seu respectivo decritor
                            teste = empilharAux(p[i][j],pilhaFim[k-1]);
                            if(teste == 0){//liberando caso dê erro
                                for(j1=0; j1<pyr; j1++){
                                    free(pilhaFim[j1]);
                                }
                                free(pilhaFim);
                                printf("\nFalha ao empilhar pilhas finais");
                                return 0;
                            }

                    }


            }
        }

    }
    //começar a printar
    Elemento *aux, *bkp;
    int altura;
    save = 0;
    altura = pilhaFim[0]->qtd;
    for(i=0; i<pyr; i++){
        //procurando o maior elemento
        if(pilhaFim[i]->qtd > altura){
            altura = pilhaFim[i]->qtd;
            save = i;
        }

    }


    //verificando empate
    int empate = 0;
    for (i = 0; i < pyr; i++) {
        if (pilhaFim[i]->qtd == altura && i != save) {
            empate = 1;
        }
    }
    //mensagem de mepate
    if (empate == 1) {
        printf("\n\t -- Empate na maior pilha (%d pecas) --\n", altura);

    }
    //mensagem de vitória
    else if(save+1 == 1){
        printf("\n\t -- O jogador que venceu foi: %sJOGADOR%d%s --\n", NEGRITO_VERMELHO, save+1 , RESET );
    }

    else if(save+1 == 2){
        printf("\n\t -- O jogador que venceu foi: %sJOGADOR%d%s --\n", NEGRITO_CIANO, save+1 , RESET );
    }

    else if(save+1 == 3){
        printf("\n\t -- O jogador que venceu foi: %sJOGADOR%d%s --\n", NEGRITO_VERDE, save+1 , RESET );
    }

    else if(save+1 == 4){
        printf("\n\t -- O jogador que venceu foi: %sJOGADOR%d%s --\n", NEGRITO_AMARELO, save+1 , RESET );
    }


    //vou fazer prints de acordo o tamanho do maior
    for(i=altura; i>0; i--){
            //percorro pelos player para para printar em ordem
            for(j = 0; j<pyr; j++){
                //caso algum player esteja no tamanho atual da altura
                if(pilhaFim[j]->qtd >= i && pilhaFim[j]->topo != NULL){
                    aux = pilhaFim[j]->topo;
                    if(aux == NULL){
                        return 0;
                    }
                    if(aux->cor == 1 ){
                        printf("%s[%2d]%s", NEGRITO_VERMELHO, pilhaFim[j]->qtd, RESET );

                    }else if(aux->cor == 2){
                        printf("%s[%2d]%s", NEGRITO_CIANO, pilhaFim[j]->qtd, RESET );

                    }else if(aux->cor == 3){
                        printf("%s[%2d]%s", NEGRITO_VERDE, pilhaFim[j]->qtd, RESET );

                    }else if(aux->cor == 4){
                        printf("%s[%2d]%s", NEGRITO_AMARELO, pilhaFim[j]->qtd, RESET );

                    }
                    //vou liberando para ir printando o topo
                     bkp = aux;
                     aux = aux->prox;
                     free(bkp);
                     pilhaFim[j]->topo = aux;
                     //libero a quantidade para ir acompanhando as pilhas
                     pilhaFim[j]->qtd--;


                }else{
                    printf("    ");

                }

            }
            printf("\n");
    }
    //liberando a pilha no final
    for (i = 0; i < pyr; i++){
        free(pilhaFim[i]);
    }

    free(pilhaFim);

    return 1;
}

