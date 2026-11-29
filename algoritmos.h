#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef ALGORTIMOS_H
#define ALGORTIMOS_H

typedef struct{
    unsigned int pagina;
    int ocupado;
    int R;
    int M;
    int ultimoAcesso;
    int tempoEntrada;
    int proximoAcesso;

} Quadro;

int fifo(Quadro memoria[], int n);
int lru(Quadro memoria[], int n);
int nru(Quadro memoria[], int n);
int nru(Quadro memoria[], int n);
int otimo(Quadro memoria[], int n);
int *prepararProximos(FILE *arquivo, int s, int totalPaginas);

#endif