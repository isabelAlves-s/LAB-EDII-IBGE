// Questão 5: existe rota entre Pau dos Ferros e Natal usando ligações de até 20 km?
// Grafo do RN, aresta entre cidades a <= 20 km, verificação com BFS.
// Uso: ./build/q5_rota [arquivo.csv]

#include <stdio.h>
#include <stdlib.h>

#include "comum.h"

#define LIMITE_KM 20.0

int main(int argc, char *argv[]) {
    const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades todas;
    if (!carregarDados(caminho, &todas)) {
        return 1;
    }
    const char *ufs[] = {"RN"};
    ListaCidades cidades;
    filtrarPorUfs(&todas, ufs, 1, &cidades);

    int origem = indicePorCodigo(&cidades, COD_PAU_DOS_FERROS);
    int destino = indicePorCodigo(&cidades, COD_NATAL);
    if (origem < 0 || destino < 0) {
        fprintf(stderr, "Erro: Pau dos Ferros (%d) ou Natal (%d) não estão nos dados.\n",
                COD_PAU_DOS_FERROS, COD_NATAL);
        return 1;
    }

    Grafo *g = criarGrafo(&cidades, LIMITE_KM);
    printf("=== Questão 5: existe rota entre Pau dos Ferros e Natal? ===\n");
    printf("Grafo do RN: %d vértices e %d arestas (ligações de até %.0f km)\n\n", g->n, g->arestas, LIMITE_KM);

    int *pai = (int *) malloc((size_t) g->n * sizeof(int));
    if (bfs(g, origem, destino, pai)) {
        // Reconstrói o caminho do destino até a origem e imprime ao contrário
        int tamanho = 0;
        for (int v = destino; v != -1; v = pai[v]) {
            tamanho++;
        }
        int *caminho_v = (int *) malloc((size_t) tamanho * sizeof(int));
        int pos = tamanho;
        for (int v = destino; v != -1; v = pai[v]) {
            caminho_v[--pos] = v;
        }
        double total = 0.0;
        printf("EXISTE rota. Sequência de municípios (%d cidades, %d trechos):\n", tamanho, tamanho - 1);
        for (int k = 0; k < tamanho; k++) {
            printf("  %2d. %s\n", k + 1, cidades.itens[caminho_v[k]].nome);
            if (k > 0) {
                total += distanciaCidades(&cidades.itens[caminho_v[k - 1]], &cidades.itens[caminho_v[k]]);
            }
        }
        printf("\nDistância somada dos trechos dessa rota: %.2f km\n", total);
        printf("(a BFS encontra a rota com MENOS cidades, não necessariamente a mais curta em km)\n");
        free(caminho_v);
    } else {
        printf("NÃO existe rota: as conexões de até %.0f km não são suficientes para ligar\n", LIMITE_KM);
        printf("%s a %s.\n", cidades.itens[origem].nome, cidades.itens[destino].nome);
        printf("\nA partir de %s só se alcançam %d município(s) (contando ele mesmo);\n",
               cidades.itens[origem].nome, contarAlcancaveis(g, origem));
        printf("a partir de %s, %d município(s).\n", cidades.itens[destino].nome, contarAlcancaveis(g, destino));
    }

    free(pai);
    destruirGrafo(g);
    liberarCidades(&cidades);
    liberarCidades(&todas);
    return 0;
}
