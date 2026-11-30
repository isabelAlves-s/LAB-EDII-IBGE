// Questão 3: municípios do RN a no máximo 100 km de Mossoró E de Pau dos Ferros.
// Uso: ./build/q3_raio [arquivo.csv]

#include <stdio.h>

#include "comum.h"

#define RAIO_KM 100.0

int main(int argc, char *argv[]) {
    const char *caminho = argc > 1 ? argv[1] : "dados/municipios.csv";

    ListaCidades todas;
    if (!carregarDados(caminho, &todas)) {
        return 1;
    }
    const char *ufs[] = {"RN"};
    ListaCidades cidades;
    filtrarPorUfs(&todas, ufs, 1, &cidades);

    int mossoro = indicePorCodigo(&cidades, COD_MOSSORO);
    int pau = indicePorCodigo(&cidades, COD_PAU_DOS_FERROS);
    if (mossoro < 0 || pau < 0) {
        fprintf(stderr, "Erro: Mossoró (%d) ou Pau dos Ferros (%d) não estão nos dados.\n",
                COD_MOSSORO, COD_PAU_DOS_FERROS);
        return 1;
    }

    printf("=== Questão 3: municípios do RN a <= %.0f km de Mossoró e de Pau dos Ferros ===\n", RAIO_KM);
    printf("Municípios do RN considerados: %d\n\n", cidades.quantidade);
    imprimirPreenchido("Município", 30);
    printf(" ");
    imprimirPreenchido("Até Mossoró (km)", 18);
    printf(" Até Pau dos Ferros (km)\n");

    int encontrados = 0, referencias = 0;
    for (int i = 0; i < cidades.quantidade; i++) {
        double dm = distanciaCidades(&cidades.itens[i], &cidades.itens[mossoro]);
        double dp = distanciaCidades(&cidades.itens[i], &cidades.itens[pau]);
        // Só entra se as DUAS distâncias forem menores ou iguais a 100 km
        if (dm <= RAIO_KM && dp <= RAIO_KM) {
            int ehReferencia = (i == mossoro || i == pau);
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

    liberarCidades(&cidades);
    liberarCidades(&todas);
    return 0;
}
