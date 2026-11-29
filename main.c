#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algoritmos.h"

int main (int argc, char *argv[]){
    if(argc != 5){
        printf ("Quantidade de argumentos invalida!\n");
        return 1; 
    }

    char *algoritmo =argv[1];
    char *nomeArquivo = argv[2];
    int paginaKB =atoi(argv[3]);
    int memoriaMB =atoi(argv[4]);



    if(paginaKB != 4 && paginaKB !=8){
        printf("Tamnho de pagina invalido!\n");
        return 1;
    }

    if( memoriaMB !=2 && memoriaMB!=4){
        printf("Tamanho de memoria!\n");
    }

    if(strcmp(algoritmo,"FIFO") !=0 &&
      strcmp(algoritmo,"LRU") !=0 &&
      strcmp(algoritmo,"NRU") !=0 &&
      strcmp(algoritmo,"OTIMO") !=0 ){
        printf("Algoritmo invalido!\n");
        return 1;
      }

    int numeroQuadros = (memoriaMB *1024) / paginaKB;

    int tamanho = paginaKB *1024;
    int s=0;

    while (tamanho > 1 ){
        tamanho = tamanho/2;
        s++;
    }
    Quadro *memoria = calloc(numeroQuadros, sizeof(Quadro));
    int totalPaginas = 1u << (32 - s);
    int *tabelaPaginas = malloc(totalPaginas * sizeof(int));

    for (int i =0; i < totalPaginas; i++){
        tabelaPaginas[i]= -1;
    }

    printf("Algoritmo: %s\n", algoritmo);
    printf("Arquivo: %s\n", nomeArquivo);
    printf("Pagina: %d KB\n", paginaKB);
    printf("Memoria: %d MB\n", memoriaMB);
    printf("Numero de quadros: %d\n", numeroQuadros);
    printf("Bits do offset: %d\n", s);
    printf("Total de paginas virtuais: %d\n", totalPaginas);
    
    free(memoria);
    free(tabelaPaginas);
    return 0; 
}