# Simulador de Memória Virtual — INF1316

Segundo trabalho de Sistemas Operacionais (2026.2) — PUC-Rio.

## Objetivo

O projeto consiste em um simulador de memória virtual desenvolvido em C. O programa simula o mapeamento de páginas virtuais para quadros de memória física e compara quatro algoritmos de substituição de páginas, contabilizando faltas de página (page faults) e escritas de páginas modificadas no disco.

## Algoritmos implementados

| Algoritmo | Critério de substituição |
|---|---|
| FIFO (First In, First Out) | Remove a página que entrou primeiro na memória. |
| LRU (Least Recently Used) | Remove a página cujo último acesso é o mais antigo. |
| NRU (Not Recently Used) | Seleciona aleatoriamente uma página da menor classe disponível, definida pelos bits R e M. |
| Ótimo (OPT) | Remove uma página que não será mais acessada ou cujo próximo acesso ocorrerá mais distante no futuro. |

No NRU, o bit R é zerado a cada 100 acessos e a semente pseudoaleatória é fixada com `srand(1)` para facilitar a reprodução dos resultados no mesmo ambiente.

No Ótimo, os próximos acessos são calculados previamente a partir do arquivo de entrada.

## Estrutura do projeto

```text
.
├── main.c          # Configuração, leitura dos acessos e simulação
├── algoritmos.c    # Implementação dos algoritmos de substituição
├── algoritmos.h    # Estruturas de dados e protótipos das funções
├── testes.sh       # Execução automatizada das 64 simulações
└── resultados.csv  # Resultados das simulações
```

Os arquivos de entrada fornecidos pelo professor devem ser extraídos na pasta `Arquivos para o trabalho2 SO/`:

- `compilador.log`
- `compressor.log`
- `matriz.log`
- `simulador.log`

Esses arquivos não fazem parte do kit de entrega.

## Pré-requisitos

- Ambiente Linux ou compatível com Bash;
- Compilador GCC;
- Utilitários Bash e `awk` para executar o script de testes.

## Compilação

Na pasta principal do projeto, execute:

```bash
gcc main.c algoritmos.c -Wall -Wextra -O2 -o sim-virtual
```

## Como executar

```bash
./sim-virtual <algoritmo> <arquivo.log> <pagina_KB> <memoria_MB>
```

### Argumentos

| Argumento | Valores aceitos |
|---|---|
| Algoritmo | `FIFO`, `LRU`, `NRU` ou `OTIMO` |
| Arquivo | Caminho para um arquivo `.log` |
| Tamanho da página | `4` ou `8` KB |
| Memória física | `2` ou `4` MB |

### Exemplo de execução

```bash
./sim-virtual LRU "Arquivos para o trabalho2 SO/matriz.log" 8 2
```

Os arquivos de entrada contêm endereços em hexadecimal, seguidos de `R` (leitura) ou `W` (escrita), como no exemplo:

```text
0044e4f8 R
0044e500 R
2f6965a0 W
```

## Funcionamento do simulador

A quantidade de quadros é calculada a partir do tamanho da memória física e do tamanho da página. Os endereços lógicos são convertidos em números de página por deslocamento de bits, descartando o offset.

O programa utiliza uma tabela de páginas para localizar os quadros ocupados e um vetor de estruturas para armazenar os bits de referência (R), modificação (M) e informações de tempo dos acessos.

Quando uma página não está presente, ocorre um page fault. Se a memória estiver cheia, o algoritmo selecionado determina qual página será substituída.

Uma escrita no disco é contabilizada apenas quando uma página modificada é removida da memória. Páginas sujas que permanecem na memória ao final da simulação não são contabilizadas.

## Testes automatizados

Foram consideradas todas as combinações possíveis entre:

- 4 algoritmos de substituição;
- 4 arquivos de entrada;
- 2 tamanhos de página;
- 2 tamanhos de memória física.

Totalizando 64 simulações.

Para executar os testes automaticamente:

```bash
chmod +x testes.sh
./testes.sh
```

O script gera o arquivo `resultados.csv`, separado por ponto e vírgula, com 64 registros e uma linha de cabeçalho.

Para conferir a quantidade de registros:

```bash
wc -l resultados.csv
```

Para visualizar os resultados no terminal:

```bash
column -s ';' -t resultados.csv
```

## Testes de validação

Além das simulações obrigatórias, foram realizados testes complementares para verificar o funcionamento do programa:

- Quantidade inválida de argumentos;
- Algoritmo inválido;
- Tamanho de página inválido;
- Tamanho de memória física inválido;
- Arquivo de entrada inexistente;
- Acessos repetidos à mesma página;
- Substituição de páginas com memória cheia;
- Contabilização de escritas de páginas sujas;
- Verificação de erros de memória.

Para realizar a verificação de memória, foram utilizados os sanitizadores AddressSanitizer e UndefinedBehaviorSanitizer.

```bash
gcc main.c algoritmos.c -Wall -Wextra -g -fsanitize=address,undefined -o sim-debug
```

## Resultados

Exemplo de resultados obtidos utilizando o arquivo `matriz.log`, páginas de 8 KB e memória física de 2 MB:

| Algoritmo | Page faults | Páginas escritas |
|---|---:|---:|
| FIFO | 6.672 | 2.281 |
| LRU | 4.745 | 1.623 |
| NRU | 39.019 | 1.278 |
| Ótimo | 2.969 | 1.109 |

Os resultados completos das 64 simulações estão disponíveis no arquivo `resultados.csv`.

## Integrantes

- Nome — Matrícula
- Nome — Matrícula

## Informações acadêmicas

- **Instituição:** Pontifícia Universidade Católica do Rio de Janeiro (PUC-Rio)
- **Disciplina:** INF1316 — Sistemas Operacionais
- **Semestre:** 2026.2
- **Trabalho:** Gerência de Memória Virtual
- **Linguagem:** C