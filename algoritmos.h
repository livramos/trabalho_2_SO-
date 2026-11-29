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

#endif