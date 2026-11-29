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

int lru(Quadro memoria[], int n) {

    int vitima = 0;

    for (int i = 1; i < n; i++) {

        if (memoria[i].ultimoAcesso <
            memoria[vitima].ultimoAcesso) {

            vitima = i;
        }
    }

    return vitima;
}

int nru(Quadro memoria[], int n) {

    int menorClasse = 4;
    int quantidade = 0;

    for (int i = 0; i < n; i++) {

        int classe = 2 * memoria[i].R + memoria[i].M;

        if (classe < menorClasse) {
            menorClasse = classe;
            quantidade = 1;
        }
        else if (classe == menorClasse) {
            quantidade++;
        }
    }

    int sorteio = rand() % quantidade;

    for (int i = 0; i < n; i++) {

        int classe = 2 * memoria[i].R + memoria[i].M;

        if (classe == menorClasse) {

            if (sorteio == 0) {
                return i;
            }

            sorteio--;
        }
    }

    return 0;
}

