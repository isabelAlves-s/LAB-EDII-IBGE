//1- considere o grafo  em que duas cidades estao conectadas se distarem ate 50 km uma da outra.
//2- utilizando essa metodologia, tem como alcançar Joao Pessoa, saindo de Pau doss Ferros?
//3-Os resultados devem aparecer no main.c.

#include <stdio.h>

#include "comum.h"

#define RAIO_KM 50.0

int main(int argc, char *argv[]) {
       const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades todas;
    if (!carregarDados(caminho, &todas)) {
        return 1;
    }
    const char *ufs[] = {"RN"};
    ListaCidades cidades;
    filtrarPorUfs(&todas, ufs, 1, &cidades);

    int destino = indicePorCodigo(&cidades, COD_JOAO_PESSOA);
    int origem = indicePorCodigo(&cidades, COD_PAU_DOS_FERROS);
    if (origem < 0 || destino < 0) {
        fprintf(stderr, "Erro: Pau dos Ferros (%d) ou João Pessoa (%d) não estão nos dados.\n",
                COD_PAU_DOS_FERROS, COD_JOAO_PESSOA);
        return 1;
    }

    printf("=== Questão 3: municípios do RN a <= %.0f km de João Pessoa e de Pau dos Ferros ===\n", RAIO_KM);
    printf("Municípios do RN considerados: %d\n\n", cidades.quantidade);
    imprimirPreenchido("Município", 30);
    printf(" ");
    imprimirPreenchido("Até João Pessoa (km)", 34);
    printf(" Até Pau dos Ferros (km)\n");

    int encontrados = 0, referencias = 0;
    for (int i = 0; i < cidades.quantidade; i++) {
        double dm = distanciaCidades(&cidades.itens[i], &cidades.itens[joao]);
        double dp = distanciaCidades(&cidades.itens[i], &cidades.itens[pau]);
        // Só entra se as DUAS distâncias forem menores ou iguais a 50 km
        if (dm <= RAIO_KM && dp <= RAIO_KM) {
            int ehReferencia = (i == joao || i == pau);
            imprimirPreenchido(cidades.itens[i].nome, 30);
            printf(" %-18.2f %.2f%s\n", dm, dp, ehReferencia ? "   (cidade de referência)" : "");
            encontrados++;
            referencias += ehReferencia;
        }
    }

    printf("\nQuantidade de municípios encontrados: %d\n", encontrados);
    if (referencias > 0) {
        printf("(%d sem contar as próprias cidades de referência, que também atendem ao critério)\n",
               encontrados - referencias);
    }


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
