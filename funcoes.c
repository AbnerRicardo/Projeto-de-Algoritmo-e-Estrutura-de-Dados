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

typedef struct elemento Elemento;


Tabuleiro * Criar(int t){

    Tabuleiro *p;
    int i, j, save, save1, save2;

    p = (Tabuleiro *)malloc(sizeof(Tabuleiro)*t);
    if(p != NULL){
        for(i=0; i<t; i++){
            p[i] = (Descritor **)malloc(sizeof(Descritor *)*t);
            if(p[i] == NULL){
                printf("\nErro ao alocar linha");
                save = i;
                for(i=0; i<save; i++){
                    free(p[i]);
                }
                free(p);
                return NULL;
            }

        }

        for(i=0; i<t; i++){
            for(j=0; j<t; j++){
               p[i][j] = (Descritor *)malloc(sizeof(Descritor));
               if(p[i][j] == NULL){
                    printf("\nERRO ao inicializar Descritor da casa");

                    save1 = i;
                    save2 = j;

                    for(i=0; i<save1; i++){
                        for(j=0; j<t; j++){
                            free(p[i][j]);
                        }
                    }

                    for(j=0; j<save2; j++){
                        free(p[save1][j]);
                    }

                    for(i=0; i<t; i++){
                        free(p[i]);
                    }

                    free(p);


                   return NULL;
               }
            }
        }

        for(i=0; i<t; i++){
            for(j=0; j<t; j++){
               p[i][j]->qtd = 0;
               p[i][j]->topo = NULL;
               p[i][j]->val = 1;
            }
        }
        return p;
    }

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

    if(p == NULL || pyr <= 0){
        return 0;

    }else{

        int exp;
        if(t%2 != 0){

            exp = ((t*t)-4)%pyr;
            if(exp == 0){
                caso1(p,t);
                return 1;

            }

            exp = ((t*t)-5)%pyr;
            if(exp == 0){
                caso2(p,t);
                return 1;
            }

            exp = ((t*t)-9)%pyr;
            if(exp == 0){
                caso3(p,t);
                return 1;
            }

        }else{

            exp = ((t*t)-4)%pyr;
            if(exp == 0){
                caso1(p,t);
                return 1;

            }else{
                caso4(p,t);
                return 1;
            }

        }

    }

    return 1;

}

int caso1(Tabuleiro *p, int t){

    //liberando os cantos

    p[t-1][t-1]->val = 0;

    p[0][0]->val = 0;

    p[0][t-1]->val = 0;

    p[t-1][0]->val = 0;

    return 1;
}

int caso2(Tabuleiro *p, int t){
    //4 cantos e meio.

    int op;

    p[t-1][t-1]->val = 0;

    p[0][0]->val = 0;

    p[0][t-1]->val = 0;

    p[t-1][0]->val = 0;

    //meio
    op = (t/2);

    p[op][op]->val = 0;

    return 1;
}

int caso3(Tabuleiro *p, int t){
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

    return 1;
}

int caso4(Tabuleiro *p, int t){
    //caso especial do 6x6 com 3 jogadores.

    p[t-1][t-1]->val = 0;

    p[0][0]->val = 0;

    p[0][t-1]->val = 0;

    p[t-1][0]->val = 0;

    //diagonal direita em cima
    p[1][t-2]->val = 0;

    //diagonal esquerda em baixo
    p[t-2][1]->val = 0;

    return 1;
}


