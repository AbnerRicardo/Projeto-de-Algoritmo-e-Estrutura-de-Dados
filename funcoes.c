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

caso1(Tabuleiro * , int , int );
caso2(Tabuleiro * , int , int );
caso3(Tabuleiro * , int , int );
caso4(Tabuleiro * , int , int );
Distri_casas(Tabuleiro * , int , int );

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





