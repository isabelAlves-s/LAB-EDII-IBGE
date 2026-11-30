// Questão 8: caixeiro viajante com 19 municípios do RN iniciados por A ou B.
// Partindo de Acari, visita todos exatamente uma vez e volta a Acari.
//
// Estratégia: Held-Karp (programação dinâmica), que dá a rota ÓTIMA. Com 19 cidades
// são 2^18 subconjuntos x 18 cidades finais, o que roda em poucos segundos.
// O programa também gera um mapa em SVG (sem mapa de fundo, só os pontos e a rota).
//
// Uso: ./build/q8_tsp [arquivo_saida.svg]

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "comum.h"

#define N 19

typedef struct {
    int codigo;
    const char *nome;
    double latitude;
    double longitude;
} Ponto;

// Dados fornecidos na atividade (centro da caixa envolvente de cada município).
// A primeira posição (Acari) é a origem.
static const Ponto PONTOS[N] = {
    {2400109, "Acari", -6.423950, -36.639350},
    {2400208, "Assú", -5.592250, -37.005600},
    {2400307, "Afonso Bezerra", -5.484150, -36.650150},
    {2400406, "Água Nova", -6.208850, -38.314950},
    {2400505, "Alexandria", -6.365650, -37.984400},
    {2400604, "Almino Afonso", -6.156850, -37.748900},
    {2400703, "Alto do Rodrigues", -5.342750, -36.687700},
    {2400802, "Angicos", -5.642400, -36.516700},
    {2400901, "Antônio Martins", -6.213250, -37.920050},
    {2401008, "Apodi", -5.628800, -37.865950},
    {2401107, "Areia Branca", -5.021650, -37.004300},
    {2401206, "Arez", -6.195250, -35.204450},
    {2401404, "Baía Formosa", -6.419300, -35.047900},
    {2401453, "Baraúna", -5.081900, -37.627650},
    {2401503, "Barcelona", -5.985350, -35.933300},
    {2401602, "Bento Fernandes", -5.670900, -35.786900},
    {2401651, "Bodó", -5.954100, -36.440700},
    {2401701, "Bom Jesus", -6.005900, -35.593800},
    {2401800, "Brejinho", -6.215850, -35.387900}
};

// Heurística do vizinho mais próximo (só para comparar com a solução ótima).
static double vizinhoMaisProximo(const double *d) {
    int visitado[N] = {0};
    int atual = 0;
    double total = 0.0;
    visitado[0] = 1;
    for (int passo = 1; passo < N; passo++) {
        int melhor = -1;
        for (int j = 0; j < N; j++) {
            if (!visitado[j] && (melhor == -1 || d[atual * N + j] < d[atual * N + melhor])) {
                melhor = j;
            }
        }
        total += d[atual * N + melhor];
        visitado[melhor] = 1;
        atual = melhor;
    }
    return total + d[atual * N + 0];
}

// Gera o mapa em SVG: projeção simples (longitude corrigida por cos(latitude)).
static int gerarSvg(const char *caminho, const int *rota, const double *d, double total) {
    FILE *f = fopen(caminho, "w");
    if (f == NULL) {
        return 0;
    }

    double latMin = PONTOS[0].latitude, latMax = latMin, lonMin = PONTOS[0].longitude, lonMax = lonMin;
    for (int i = 1; i < N; i++) {
        if (PONTOS[i].latitude < latMin) latMin = PONTOS[i].latitude;
        if (PONTOS[i].latitude > latMax) latMax = PONTOS[i].latitude;
        if (PONTOS[i].longitude < lonMin) lonMin = PONTOS[i].longitude;
        if (PONTOS[i].longitude > lonMax) lonMax = PONTOS[i].longitude;
    }
    double latMedia = (latMin + latMax) / 2.0;
    double fatorLon = cos(latMedia * 3.14159265358979323846 / 180.0);

    double largura = 1100.0, margem = 110.0;
    double escala = (largura - 2 * margem) / ((lonMax - lonMin) * fatorLon);   // pixels por grau de latitude
    double altura = (latMax - latMin) * escala + 2 * margem;
    double pxPorKm = escala / 111.19;   // 1 grau de latitude = ~111,19 km

    fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%.0f\" height=\"%.0f\" viewBox=\"0 0 %.0f %.0f\" font-family=\"sans-serif\">\n",
            largura, altura + 40, largura, altura + 40);
    fprintf(f, "<defs><marker id=\"seta\" viewBox=\"0 0 10 10\" refX=\"9\" refY=\"5\" markerWidth=\"7\" markerHeight=\"7\" orient=\"auto-start-reverse\">"
               "<path d=\"M0,0 L10,5 L0,10 z\" fill=\"#c0392b\"/></marker></defs>\n");
    fprintf(f, "<rect width=\"100%%\" height=\"100%%\" fill=\"#f7f5ef\"/>\n");
    fprintf(f, "<text x=\"%.0f\" y=\"34\" font-size=\"22\" font-weight=\"bold\" fill=\"#222\">Caixeiro viajante: 19 municípios do RN (A e B), saindo de Acari</text>\n", margem - 60);
    fprintf(f, "<text x=\"%.0f\" y=\"58\" font-size=\"15\" fill=\"#444\">Rota ótima (Held-Karp): %.2f km em linha reta (Haversine), sem mapa de fundo</text>\n", margem - 60, total);

    // Trechos da rota
    for (int k = 0; k < N; k++) {
        const Ponto *a = &PONTOS[rota[k]];
        const Ponto *b = &PONTOS[rota[k + 1]];
        double x1 = margem + (a->longitude - lonMin) * fatorLon * escala;
        double y1 = margem + (latMax - a->latitude) * escala;
        double x2 = margem + (b->longitude - lonMin) * fatorLon * escala;
        double y2 = margem + (latMax - b->latitude) * escala;
        fprintf(f, "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"#c0392b\" stroke-width=\"2\" marker-end=\"url(#seta)\"/>\n",
                x1, y1, x2, y2);
        (void) d;
    }

    // Cidades, numeradas pela ordem de visitação
    for (int k = 0; k < N; k++) {
        const Ponto *p = &PONTOS[rota[k]];
        double x = margem + (p->longitude - lonMin) * fatorLon * escala;
        double y = margem + (latMax - p->latitude) * escala;
        const char *cor = (k == 0) ? "#1e8449" : "#2c3e50";
        fprintf(f, "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"6\" fill=\"%s\" stroke=\"white\" stroke-width=\"1.5\"/>\n", x, y, cor);
        double desloc = (k % 2 == 0) ? -11.0 : 20.0;   // alterna o rótulo acima/abaixo para reduzir sobreposição
        fprintf(f, "<text x=\"%.1f\" y=\"%.1f\" font-size=\"13\" fill=\"#111\" text-anchor=\"middle\">%d. %s</text>\n",
                x, y + desloc, k + 1, p->nome);
    }

    // Barra de escala de 20 km
    double barra = 20.0 * pxPorKm;
    fprintf(f, "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"#222\" stroke-width=\"3\"/>\n",
            margem - 60, altura + 10, margem - 60 + barra, altura + 10);
    fprintf(f, "<text x=\"%.1f\" y=\"%.1f\" font-size=\"13\" fill=\"#222\">20 km</text>\n", margem - 60 + barra + 8, altura + 15);
    fprintf(f, "<text x=\"%.0f\" y=\"%.1f\" font-size=\"12\" fill=\"#555\">Verde = origem (Acari). Números = ordem de visitação.</text>\n",
            largura - 420, altura + 15);
    fprintf(f, "</svg>\n");
    fclose(f);
    return 1;
}

int main(int argc, char *argv[]) {
    const char *caminhoSvg = argc > 1 ? argv[1] : "saida/q8_rota.svg";

    // Matriz de distâncias (grafo completo com 19 vértices)
    double d[N * N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            d[i * N + j] = haversine(PONTOS[i].latitude, PONTOS[i].longitude,
                                     PONTOS[j].latitude, PONTOS[j].longitude);
        }
    }

    int rota[N + 1];
    double total = tspExato(N, d, rota);
    if (total < 0) {
        fprintf(stderr, "Erro: não foi possível resolver o caixeiro viajante.\n");
        return 1;
    }

    printf("=== Questão 8: caixeiro viajante (19 municípios do RN iniciados por A ou B) ===\n");
    printf("Grafo completo com %d vértices e %d arestas; origem: %s.\n", N, N * (N - 1) / 2, PONTOS[0].nome);
    printf("Método: Held-Karp (exato). A rota abaixo é a de MENOR distância possível.\n\n");

    printf("%-4s ", "Ord.");
    imprimirPreenchido("Município", 20);
    printf(" ");
    imprimirPreenchido("Código", 9);
    printf(" Trecho desde a cidade anterior (km)\n");
    for (int k = 0; k < N; k++) {
        if (k == 0) {
            printf("%-4d ", k + 1);
            imprimirPreenchido(PONTOS[rota[k]].nome, 20);
            printf(" %-9d (origem)\n", PONTOS[rota[k]].codigo);
        } else {
            printf("%-4d ", k + 1);
            imprimirPreenchido(PONTOS[rota[k]].nome, 20);
            printf(" %-9d %.2f\n", PONTOS[rota[k]].codigo, d[rota[k - 1] * N + rota[k]]);
        }
    }
    printf("%-4s ", "ret.");
    imprimirPreenchido(PONTOS[0].nome, 20);
    printf(" %-9d %.2f (retorno)\n", PONTOS[0].codigo, d[rota[N - 1] * N + rota[N]]);
    printf("\nDistância total da rota (Haversine): %.2f km\n", total);
    printf("Para comparação, o vizinho mais próximo (heurística) dá %.2f km.\n", vizinhoMaisProximo(d));

    printf("\nPontos na ordem da rota (latitude,longitude), para traçar no Google Maps:\n");
    for (int k = 0; k <= N; k++) {
        printf("  %.6f,%.6f  %s\n", PONTOS[rota[k]].latitude, PONTOS[rota[k]].longitude, PONTOS[rota[k]].nome);
    }

    printf("\nObservação: %.2f km é distância geográfica (grande círculo, em linha reta entre\n", total);
    printf("cada par consecutivo). A distância por estradas exibida pelo Google Maps é maior,\n");
    printf("porque as rodovias contornam relevo e seguem o traçado das vias.\n");

    if (gerarSvg(caminhoSvg, rota, d, total)) {
        printf("\nMapa gerado em: %s\n", caminhoSvg);
    } else {
        fprintf(stderr, "\nAviso: não foi possível gravar o mapa em %s (a pasta existe?)\n", caminhoSvg);
    }
    return 0;
}
