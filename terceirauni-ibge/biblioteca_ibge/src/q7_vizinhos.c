// Questão 7: município com mais vizinhos (a <= 15 km) em cada UF.
// Grafo com TODOS os municípios; vizinhos podem ser de outra UF.
// Uso: ./build/q7_vizinhos [arquivo.csv] [saida.csv]
// Se "saida.csv" for informado, grava também o resultado em CSV.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comum.h"

#define LIMITE_KM 15.0

static const char *const SIGLAS[] = {
    "AC", "AL", "AP", "AM", "BA", "CE", "DF", "ES", "GO", "MA", "MT", "MS", "MG", "PA",
    "PB", "PR", "PE", "PI", "RJ", "RN", "RS", "RO", "RR", "SC", "SP", "SE", "TO"
};
#define QTD_SIGLAS 27

int main(int argc, char *argv[]) {
    const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades cidades;
    if (!carregarDados(caminho, &cidades)) {
        return 1;
    }

    int n = cidades.quantidade;
    int *grau = (int *) malloc((size_t) n * sizeof(int));
    int *outraUf = (int *) malloc((size_t) n * sizeof(int));
    contarVizinhos(&cidades, LIMITE_KM, grau, outraUf);

    FILE *csv = NULL;
    if (argc > 2) {
        csv = fopen(argv[2], "w");
        if (csv == NULL) {
            fprintf(stderr, "Aviso: não foi possível gravar %s\n", argv[2]);
        } else {
            fprintf(csv, "UF;Município;Código IBGE;Vizinhos;De outra UF\n");
        }
    }

    printf("=== Questão 7: município com mais vizinhos (<= %.0f km) por UF ===\n", LIMITE_KM);
    printf("Municípios considerados: %d\n\n", n);
    printf("%-4s ", "UF");
    imprimirPreenchido("Município", 30);
    printf(" ");
    imprimirPreenchido("Código", 9);
    printf(" %-9s %s\n", "Vizinhos", "De outra UF");

    for (int s = 0; s < QTD_SIGLAS; s++) {
        // Primeiro acha o maior grau da UF...
        int maior = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(cidades.itens[i].uf, SIGLAS[s]) == 0 && grau[i] > maior) {
                maior = grau[i];
            }
        }
        if (maior < 0) {
            printf("%-4s (nenhum município nos dados)\n", SIGLAS[s]);
            continue;
        }
        // ...depois mostra TODOS os municípios com esse grau (empates)
        for (int i = 0; i < n; i++) {
            if (strcmp(cidades.itens[i].uf, SIGLAS[s]) == 0 && grau[i] == maior) {
                printf("%-4s ", SIGLAS[s]);
                imprimirPreenchido(cidades.itens[i].nome, 30);
                printf(" %-9d %-9d %d\n", cidades.itens[i].codigo, grau[i], outraUf[i]);
                if (csv != NULL) {
                    fprintf(csv, "%s;%s;%d;%d;%d\n", SIGLAS[s], cidades.itens[i].nome,
                            cidades.itens[i].codigo, grau[i], outraUf[i]);
                }
            }
        }
    }

    if (csv != NULL) {
        fclose(csv);
    }
    free(grau);
    free(outraUf);
    liberarCidades(&cidades);
    return 0;
}
