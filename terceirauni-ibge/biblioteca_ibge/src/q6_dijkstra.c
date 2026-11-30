// Questão 6: menor rota por distância entre Pau dos Ferros e João Pessoa (Dijkstra).
// Grafo de RN + CE + PB, aresta entre cidades a <= 30 km (inclusive entre estados diferentes).
// Uso: ./build/q6_dijkstra [arquivo.csv]

#include <stdio.h>
#include <stdlib.h>

#include "comum.h"

#define LIMITE_KM 30.0

// Roda o Dijkstra e imprime o resultado. Devolve 1 se havia caminho.
static int mostrarRota(const ListaCidades *cidades, double limite, int origem, int destino) {
    Grafo *g = criarGrafo(cidades, limite);
    printf("Grafo: %d vértices e %d arestas (ligações de até %.2f km)\n", g->n, g->arestas, limite);

    int *pai = (int *) malloc((size_t) g->n * sizeof(int));
    double total = dijkstra(g, origem, destino, pai);

    if (total < 0) {
        printf("NÃO existe caminho entre %s e %s com esse limite.\n",
               cidades->itens[origem].nome, cidades->itens[destino].nome);
    } else {
        // Reconstrói o caminho (do destino para a origem) e imprime na ordem certa
        int tamanho = 0;
        for (int v = destino; v != -1; v = pai[v]) {
            tamanho++;
        }
        int *caminho = (int *) malloc((size_t) tamanho * sizeof(int));
        int pos = tamanho;
        for (int v = destino; v != -1; v = pai[v]) {
            caminho[--pos] = v;
        }

        printf("Menor rota (%d cidades, %d trechos):\n", tamanho, tamanho - 1);
        for (int k = 0; k < tamanho; k++) {
            const Cidade *c = &cidades->itens[caminho[k]];
            if (k == 0) {
                printf("  ");
                imprimirPreenchido(c->nome, 30);
                printf(" (%s)\n", c->uf);
            } else {
                double trecho = distanciaCidades(&cidades->itens[caminho[k - 1]], c);
                printf("  -> ");
                imprimirPreenchido(c->nome, 27);
                printf(" (%s)  trecho: %7.2f km\n", c->uf, trecho);
            }
        }
        printf("Distância total: %.2f km\n", total);
        free(caminho);
    }

    free(pai);
    destruirGrafo(g);
    return total >= 0;
}

int main(int argc, char *argv[]) {
    const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades todas;
    if (!carregarDados(caminho, &todas)) {
        return 1;
    }
    const char *ufs[] = {"RN", "CE", "PB"};
    ListaCidades cidades;
    filtrarPorUfs(&todas, ufs, 3, &cidades);

    int origem = indicePorCodigo(&cidades, COD_PAU_DOS_FERROS);
    int destino = indicePorCodigo(&cidades, COD_JOAO_PESSOA);
    if (origem < 0 || destino < 0) {
        fprintf(stderr, "Erro: Pau dos Ferros (%d) ou João Pessoa (%d) não estão nos dados.\n",
                COD_PAU_DOS_FERROS, COD_JOAO_PESSOA);
        return 1;
    }

    printf("=== Questão 6: menor rota entre Pau dos Ferros e João Pessoa ===\n");
    printf("Municípios considerados (RN, CE e PB): %d\n\n", cidades.quantidade);

    if (!mostrarRota(&cidades, LIMITE_KM, origem, destino)) {
        // Sem caminho: calcula o menor limite que tornaria a rota possível
        double minimo = limiteMinimoConexao(&cidades, origem, destino);
        printf("\nDiscussão: o menor limite que liga as duas cidades é %.2f km (a maior ligação\n", minimo);
        printf("que a melhor rota é obrigada a usar). Com qualquer limite menor que esse, as cidades\n");
        printf("ficam em partes desconectadas do grafo. Com esse limite (com folga para evitar\n");
        printf("erro de arredondamento), o resultado é:\n\n");
        mostrarRota(&cidades, minimo + 0.0001, origem, destino);
    }

    liberarCidades(&cidades);
    liberarCidades(&todas);
    return 0;
}
