#include "algoritmos.h"

int fifo(Quadro memoria[], int n) {

    int vitima = 0;

    for (int i = 1; i < n; i++) {

        if (memoria[i].tempoEntrada <
            memoria[vitima].tempoEntrada) {

            vitima = i;
        }
    }

    return vitima;
}