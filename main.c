
int main(){

    //utilizado para que toda vez que iniciar o programa, gere numeros diferentes, alimentando com sementes diferentes.
    srand((unsigned int)time(NULL));

    Tabuleiro *tabu;
    int t, pyr;
    tabu == NULL;

    printf("Qual o tamanho do tabuleiro: 5x5, 6x6, 7x7, 8x8, 9x9, 10x10? [ESCOLHA: 5, 6, 7, 8, 9, 10]: ") ;
    scanf("%d", &t );
    printf("\n");
    tabu = Criar(t);

    printf("Quantos jogadores: 2, 3, 4?");
    scanf("%d", &pyr );

    Distribuir(tabu,t,pyr);


    return 0;
}
