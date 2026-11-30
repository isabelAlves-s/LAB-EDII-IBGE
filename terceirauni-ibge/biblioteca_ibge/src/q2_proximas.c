// Questão 2: as 10 cidades mais próximas de Pau dos Ferros (RN, PB e CE).
// Uso: ./build/q2_proximas [arquivo.csv]

#include <stdio.h>
#include <stdlib.h>

#include "comum.h"

// Par município-distância, para poder ordenar.
typedef struct {
    int indice;         // posição da cidade na lista
    double distancia;   // distância até a cidade de referência, em km
} Par;

static int compararPares(const void *x, const void *y) {
    double dx = ((const Par *) x)->distancia;
    double dy = ((const Par *) y)->distancia;
    return (dx > dy) - (dx < dy);
}

int main(int argc, char *argv[]) {
    const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades todas;
    if (!carregarDados(caminho, &todas)) {
        return 1;
    }
    const char *ufs[] = {"RN", "PB", "CE"};
    ListaCidades cidades;
    filtrarPorUfs(&todas, ufs, 3, &cidades);

    int ref = indicePorCodigo(&cidades, COD_PAU_DOS_FERROS);
    if (ref < 0) {
        fprintf(stderr, "Erro: Pau dos Ferros (%d) não está nos dados.\n", COD_PAU_DOS_FERROS);
        return 1;
    }

    // Calcula a distância de Pau dos Ferros até cada município (menos ele mesmo)
    Par *pares = (Par *) malloc((size_t) cidades.quantidade * sizeof(Par));
    int total = 0;
    for (int i = 0; i < cidades.quantidade; i++) {
        if (i != ref) {
            pares[total].indice = i;
            pares[total].distancia = distanciaCidades(&cidades.itens[ref], &cidades.itens[i]);
            total++;
        }
    }
    qsort(pares, (size_t) total, sizeof(Par), compararPares);

    printf("=== Questão 2: 10 cidades mais próximas de %s ===\n", cidades.itens[ref].nome);
    printf("Municípios considerados (RN, PB e CE): %d\n\n", cidades.quantidade);
    printf("%-4s ", "Pos.");
    imprimirPreenchido("Município", 30);
    printf(" %-4s %-9s %s\n", "UF", "Código", "Distância (km)");
    for (int k = 0; k < 10 && k < total; k++) {
        const Cidade *c = &cidades.itens[pares[k].indice];
        printf("%-4d ", k + 1);
        imprimirPreenchido(c->nome, 30);
        printf(" %-4s %-9d %.2f\n", c->uf, c->codigo, pares[k].distancia);
    }

    free(pares);
    liberarCidades(&cidades);
    liberarCidades(&todas);
    return 0;
}
