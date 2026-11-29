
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
        printf("Tamanho de memoria invalido!\n");
        return 1;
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

    if (memoria == NULL || tabelaPaginas == NULL) {
    printf("Erro de alocacao!\n");
    free(memoria);
    free(tabelaPaginas);
    return 1;
    }

    for (int i =0; i < totalPaginas; i++){
        tabelaPaginas[i]= -1;
    }
    
    FILE *arquivo = fopen("/home/livizramosabacaxi69/trabalho_2_SO-/Arquivos para o trabalho2 SO/matriz.log", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        free(memoria);
        free(tabelaPaginas);
        return 1;
    }

    unsigned int endereco;
    unsigned int pagina;
    char operacao;
    int time = 0;
    int pageFaults = 0;
    int paginasEscritas = 0;
    int quadrosOcupados = 0;
    srand(1);
    int *proximos = NULL;

    if (strcmp(algoritmo, "OTIMO") == 0) {
        proximos = prepararProximos(arquivo, s, totalPaginas);
        if (proximos == NULL) {
            printf("Erro ao preparar acessos futuros!\n");
            fclose(arquivo);
            free(memoria);
            free(tabelaPaginas);
            return 1;
        }
    }

    while (fscanf(arquivo, "%x %c", &endereco, &operacao) == 2) {
        if (strcmp(algoritmo, "NRU") == 0 &&
        time > 0 && time % 100 == 0) {

             for (int i = 0; i < quadrosOcupados; i++) {
                memoria[i].R = 0;
            }
        }
        pagina = endereco >> s;
        int quadro = tabelaPaginas[pagina];
         if (quadro == -1) {
             pageFaults++;
              if (quadrosOcupados < numeroQuadros) {

                quadro = quadrosOcupados;
                quadrosOcupados++;
                }
              else {

                    if (strcmp(algoritmo, "FIFO") == 0) {
                    quadro = fifo(memoria, numeroQuadros);
                    }
                    else if (strcmp(algoritmo, "LRU") == 0) {
                     quadro = lru(memoria, numeroQuadros);
                    }
                    else if (strcmp(algoritmo, "NRU") == 0) {
                        quadro = nru(memoria, numeroQuadros);
                    }
                    else {
                    quadro = otimo(memoria, numeroQuadros);
                     } 
                    
                     if (memoria[quadro].M == 1) {
                     paginasEscritas++;
                    }

                     tabelaPaginas[memoria[quadro].pagina] = -1;
                     }

            memoria[quadro].pagina = pagina;
            memoria[quadro].ocupado = 1;
            memoria[quadro].R = 0;
            memoria[quadro].M = 0;
            memoria[quadro].tempoEntrada = time;
            tabelaPaginas[pagina] = quadro;
        
         }

          memoria[quadro].R = 1;
          memoria[quadro].ultimoAcesso = time;

        if (proximos != NULL) {
             memoria[quadro].proximoAcesso = proximos[time];
        }

        if (operacao == 'W') {
            memoria[quadro].M = 1;
        }

        time++;
    }
    fclose(arquivo);
    printf("Total de acessos: %d\n", time);
    printf("Numero de faltas de paginas: %d\n", pageFaults);
    printf("Numero de paginas escritas: %d\n", paginasEscritas);
    printf("Algoritmo: %s\n", algoritmo);
    printf("Arquivo: %s\n", nomeArquivo);
    printf("Pagina: %d KB\n", paginaKB);
    printf("Memoria: %d MB\n", memoriaMB);
    printf("Numero de quadros: %d\n", numeroQuadros);
    printf("Bits do offset: %d\n", s);
    printf("Total de paginas virtuais: %d\n", totalPaginas);
    
    free(proximos);
    free(memoria);
    free(tabelaPaginas);
    return 0; 
}