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

int *prepararProximos(FILE *arquivo, int s, int totalPaginas) {

    unsigned int endereco;
    char operacao;
    int n = 0;

   
    while (fscanf(arquivo, "%x %c", &endereco, &operacao) == 2) {
        n++;
    }

    
    if (ferror(arquivo) || fseek(arquivo, 0, SEEK_SET) != 0) {
        return NULL;
    }

    int *proximos = malloc((n > 0 ? n : 1) * sizeof(int));
    int *ultimo = malloc(totalPaginas * sizeof(int));

    if (proximos == NULL || ultimo == NULL) {
        free(proximos);
        free(ultimo);
        return NULL;
    }

    for (int i = 0; i < totalPaginas; i++) {
        ultimo[i] = -1;
    }

   
    for (int i = 0; i < n; i++) {

        if (fscanf(arquivo, "%x %c", &endereco, &operacao) != 2) {
            free(proximos);
            free(ultimo);
            return NULL;
        }

        unsigned int pagina = endereco >> s;

        proximos[i] = -1;

        if (ultimo[pagina] != -1) {
            proximos[ultimo[pagina]] = i;
        }

        ultimo[pagina] = i;
    }

    free(ultimo);


    if (fseek(arquivo, 0, SEEK_SET) != 0) {
        free(proximos);
        return NULL;
    }

    return proximos;
}

int otimo(Quadro memoria[], int n) {

    int vitima = 0;

    for (int i = 0; i < n; i++) {

        // Se nunca mais sera acessada, pode remover
        if (memoria[i].proximoAcesso == -1) {
            return i;
        }

        // Escolher a pagina com acesso mais distante
        if (memoria[i].proximoAcesso >
            memoria[vitima].proximoAcesso) {

            vitima = i;
        }
    }

    return vitima;
}