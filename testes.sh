
#!/bin/bash

set -euo pipefail

pasta="Arquivos para o trabalho2 SO"

echo "Arquivo;Algoritmo;Pagina_KB;Memoria_MB;Page_Faults;Paginas_Escritas" > resultados.csv

contador=0

for arquivo in compilador matriz compressor simulador
do
    for algoritmo in FIFO LRU NRU OTIMO
    do
        for pagina in 4 8
        do
            for memoria in 2 4
            do
                resultado=$(./sim-virtual "$algoritmo" "$pasta/$arquivo.log" "$pagina" "$memoria")

                faltas=$(echo "$resultado" | awk -F ': ' '/^Numero de faltas de paginas:/ {print $2}')

                escritas=$(echo "$resultado" | awk -F ': ' '/^Numero de paginas escritas:/ {print $2}')

                if [[ ! "$faltas" =~ ^[0-9]+$ || ! "$escritas" =~ ^[0-9]+$ ]]; then
                    echo "Erro ao coletar os resultados!"
                    exit 1
                fi

                echo "$arquivo;$algoritmo;$pagina;$memoria;$faltas;$escritas" >> resultados.csv

                contador=$((contador + 1))

                echo "[$contador/64] $arquivo - $algoritmo - $pagina KB - $memoria MB"
            done
        done
    done
done

echo "Simulacoes finalizadas!"
echo "Resultados salvos em resultados.csv"
