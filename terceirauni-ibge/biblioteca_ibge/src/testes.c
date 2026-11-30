// Testes dos algoritmos compartilhados (comum.c), sem precisar de internet.
// Uso: ./build/testes

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comum.h"

static int total = 0, falhas = 0;

static void verificar(int condicao, const char *descricao) {
    total++;
    if (!condicao) {
        falhas++;
    }
    printf("  [%s] %s\n", condicao ? "OK" : "ERRO", descricao);
}

static int quase(double a, double b, double tolerancia) {
    return fabs(a - b) <= tolerancia;
}

// Monta uma lista com cidades em uma linha norte-sul (mesma longitude).
// Cada "passo" de 0,1 grau de latitude vale cerca de 11,12 km.
static ListaCidades linha(int quantidade, const double *latitudes, const char *uf) {
    ListaCidades l;
    l.itens = (Cidade *) calloc((size_t) quantidade, sizeof(Cidade));
    l.quantidade = quantidade;
    for (int i = 0; i < quantidade; i++) {
        l.itens[i].codigo = 1000000 + i;
        snprintf(l.itens[i].nome, TAM_NOME, "C%d", i);
        snprintf(l.itens[i].uf, 3, "%s", uf);
        l.itens[i].latitude = latitudes[i];
        l.itens[i].longitude = -38.0;
    }
    return l;
}

static void teste_haversine(void) {
    printf("\nHaversine\n");
    // Exemplo do próprio enunciado: Natal x Pau dos Ferros = 326,38 km
    double d = haversine(-5.801900, -35.222700, -6.102950, -38.158300);
    verificar(quase(d, 326.38, 0.005), "Natal x Pau dos Ferros = 326,38 km (exemplo do enunciado)");
    verificar(haversine(-6.0, -38.0, -6.0, -38.0) == 0.0, "distância de um ponto para ele mesmo é 0");
    verificar(quase(haversine(-5.8, -35.2, -6.1, -38.1), haversine(-6.1, -38.1, -5.8, -35.2), 1e-9), "distância é simétrica");
    // 1 grau de latitude = R * pi/180 = 111,19 km
    verificar(quase(haversine(0.0, 0.0, 1.0, 0.0), 6371.0 * 3.14159265358979323846 / 180.0, 1e-6), "1 grau de latitude = 111,19 km");
}

static void teste_grafo_bfs_dijkstra(void) {
    printf("\nGrafo, BFS e Dijkstra\n");
    // Cinco cidades em linha, separadas por 0,2 grau (~22,24 km) cada
    double lat[5] = {-6.0, -6.2, -6.4, -6.6, -6.8};
    ListaCidades l = linha(5, lat, "RN");
    double passo = distanciaCidades(&l.itens[0], &l.itens[1]);

    Grafo *g25 = criarGrafo(&l, 25.0);
    int pai[5];
    verificar(g25->arestas == 4, "limite 25 km: 4 arestas (só cidades vizinhas na linha)");
    verificar(bfs(g25, 0, 4, pai) == 1, "BFS acha rota da primeira à última cidade");
    verificar(pai[4] == 3 && pai[3] == 2 && pai[2] == 1 && pai[1] == 0 && pai[0] == -1, "BFS devolve o caminho 0-1-2-3-4");
    verificar(contarAlcancaveis(g25, 0) == 5, "5 cidades alcançáveis");
    double dist = dijkstra(g25, 0, 4, pai);
    verificar(quase(dist, 4 * passo, 1e-9), "Dijkstra: distância = soma dos 4 trechos");

    Grafo *g20 = criarGrafo(&l, 20.0);
    verificar(g20->arestas == 0, "limite 20 km: nenhuma aresta");
    verificar(bfs(g20, 0, 4, pai) == 0, "BFS: sem rota quando o limite é pequeno demais");
    verificar(dijkstra(g20, 0, 4, pai) < 0, "Dijkstra: devolve -1 quando não há caminho");
    verificar(contarAlcancaveis(g20, 0) == 1, "só a própria cidade é alcançável");
    destruirGrafo(g25);
    destruirGrafo(g20);
    liberarCidades(&l);

    // Dijkstra deve preferir o caminho de menor distância, não o de menos cidades.
    // A(0) - B(1) - C(2) em linha, com A-C acima do limite; D fica longe da linha (desvio maior).
    ListaCidades t;
    t.quantidade = 4;
    t.itens = (Cidade *) calloc(4, sizeof(Cidade));
    double la[4] = {-6.0, -6.2, -6.4, -6.2};
    double lo[4] = {-38.0, -38.0, -38.0, -38.18};
    for (int i = 0; i < 4; i++) {
        t.itens[i].codigo = 2000000 + i;
        snprintf(t.itens[i].nome, TAM_NOME, "T%d", i);
        snprintf(t.itens[i].uf, 3, "RN");
        t.itens[i].latitude = la[i];
        t.itens[i].longitude = lo[i];
    }
    Grafo *gt = criarGrafo(&t, 30.0);
    int p4[4];
    double melhor = dijkstra(gt, 0, 2, p4);
    double viaB = distanciaCidades(&t.itens[0], &t.itens[1]) + distanciaCidades(&t.itens[1], &t.itens[2]);
    double viaD = distanciaCidades(&t.itens[0], &t.itens[3]) + distanciaCidades(&t.itens[3], &t.itens[2]);
    verificar(viaD > viaB, "preparação: o desvio por D é mais longo que o caminho por B");
    verificar(quase(melhor, viaB, 1e-9) && p4[2] == 1, "Dijkstra escolhe o caminho por B (o mais curto)");
    destruirGrafo(gt);
    liberarCidades(&t);
}

static void teste_limite_minimo(void) {
    printf("\nLimite mínimo de conexão (Kruskal)\n");
    // Lacunas entre cidades consecutivas: 0,1 grau (~11 km), 0,3 grau (~33 km), 0,15 grau (~17 km)
    double lat[4] = {-6.0, -6.1, -6.4, -6.55};
    ListaCidades l = linha(4, lat, "RN");
    double lacunaMaior = distanciaCidades(&l.itens[1], &l.itens[2]);
    double minimo = limiteMinimoConexao(&l, 0, 3);
    verificar(quase(minimo, lacunaMaior, 1e-9), "o limite mínimo é a maior lacuna do caminho (~33,36 km)");
    Grafo *abaixo = criarGrafo(&l, minimo - 0.001);
    Grafo *igual = criarGrafo(&l, minimo + 0.0001);
    int pai[4];
    verificar(bfs(abaixo, 0, 3, pai) == 0, "um pouco abaixo desse limite: sem rota");
    verificar(bfs(igual, 0, 3, pai) == 1, "nesse limite: há rota");
    destruirGrafo(abaixo);
    destruirGrafo(igual);
    liberarCidades(&l);
}

static void teste_vizinhos(void) {
    printf("\nContagem de vizinhos (questão 7)\n");
    // A, B, C em RN e D em CE, em linha com passos de 0,1 grau (~11 km); limite 15 km
    ListaCidades l;
    l.quantidade = 4;
    l.itens = (Cidade *) calloc(4, sizeof(Cidade));
    const char *uf[4] = {"RN", "RN", "RN", "CE"};
    for (int i = 0; i < 4; i++) {
        l.itens[i].codigo = 3000000 + i;
        snprintf(l.itens[i].nome, TAM_NOME, "V%d", i);
        snprintf(l.itens[i].uf, 3, "%s", uf[i]);
        l.itens[i].latitude = -6.0 - 0.1 * i;
        l.itens[i].longitude = -38.0;
    }
    int grau[4], outra[4];
    contarVizinhos(&l, 15.0, grau, outra);
    verificar(grau[0] == 1 && grau[1] == 2 && grau[2] == 2 && grau[3] == 1, "graus 1, 2, 2, 1 na linha");
    verificar(outra[2] == 1 && outra[3] == 1 && outra[0] == 0 && outra[1] == 0, "só a ligação RN-CE conta como outra UF");
    liberarCidades(&l);
}

// Força bruta para comparar com o Held-Karp (n pequeno).
static void permutar(int n, const double *d, int *perm, int pos, int *usado, double atual, double *melhor) {
    if (atual >= *melhor) {
        return;
    }
    if (pos == n) {
        double fecho = atual + d[perm[n - 1] * n + 0];
        if (fecho < *melhor) {
            *melhor = fecho;
        }
        return;
    }
    for (int j = 1; j < n; j++) {
        if (!usado[j]) {
            usado[j] = 1;
            perm[pos] = j;
            permutar(n, d, perm, pos + 1, usado, atual + d[perm[pos - 1] * n + j], melhor);
            usado[j] = 0;
        }
    }
}

static void teste_tsp(void) {
    printf("\nCaixeiro viajante (Held-Karp x força bruta)\n");
    int tamanhos[3] = {4, 7, 9};
    srand(12345);
    for (int t = 0; t < 3; t++) {
        int n = tamanhos[t];
        double *d = (double *) malloc((size_t) n * n * sizeof(double));
        double lat[16], lon[16];
        for (int i = 0; i < n; i++) {
            lat[i] = -6.5 + (rand() % 1000) / 1000.0;
            lon[i] = -38.0 + (rand() % 1000) / 1000.0;
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                d[i * n + j] = haversine(lat[i], lon[i], lat[j], lon[j]);
            }
        }
        int rota[17], perm[16] = {0}, usado[16] = {0};
        double exato = tspExato(n, d, rota);
        double bruto = INFINITY;
        usado[0] = 1;
        permutar(n, d, perm, 1, usado, 0.0, &bruto);

        char texto[100];
        snprintf(texto, sizeof(texto), "n = %d: Held-Karp (%.3f km) = força bruta (%.3f km)", n, exato, bruto);
        verificar(quase(exato, bruto, 1e-9), texto);

        // A rota devolvida deve ser válida e ter o comprimento informado
        int visitas[16] = {0}, valida = (rota[0] == 0 && rota[n] == 0);
        double soma = 0.0;
        for (int k = 0; k < n; k++) {
            visitas[rota[k]]++;
            soma += d[rota[k] * n + rota[k + 1]];
        }
        for (int i = 0; i < n; i++) {
            valida = valida && visitas[i] == 1;
        }
        verificar(valida && quase(soma, exato, 1e-9), "rota começa e termina na origem, visita todos 1 vez e soma o valor informado");
        free(d);
    }
    verificar(tspExato(1, NULL, NULL) < 0, "n < 2 é recusado");
}

static void teste_leitura(void) {
    printf("\nLeitura do CSV\n");
    const char *arquivo = "/tmp/biblioteca_ibge_teste.csv";
    FILE *f = fopen(arquivo, "w");
    fprintf(f, "# comentário\ncodigo;nome;uf;latitude;longitude\n");
    fprintf(f, "2409407;Pau dos Ferros;RN;-6.102950;-38.158300\n");
    fprintf(f, "linha quebrada\n");
    fprintf(f, "2300101;Abaiara;CE;-7.358000;-39.035000\n\n");
    fclose(f);

    ListaCidades l;
    verificar(carregarCidades(arquivo, &l) == 1, "abre o arquivo");
    verificar(l.quantidade == 2, "lê 2 municípios e ignora cabeçalho, comentário e linhas inválidas");
    verificar(l.quantidade == 2 && strcmp(l.itens[0].nome, "Pau dos Ferros") == 0 && strcmp(l.itens[0].uf, "RN") == 0
              && quase(l.itens[0].latitude, -6.10295, 1e-9), "campos lidos corretamente");
    verificar(indicePorCodigo(&l, 2300101) == 1 && indicePorCodigo(&l, 1) == -1, "indicePorCodigo");
    const char *ufs[] = {"CE"};
    ListaCidades so_ce;
    filtrarPorUfs(&l, ufs, 1, &so_ce);
    verificar(so_ce.quantidade == 1 && strcmp(so_ce.itens[0].nome, "Abaiara") == 0, "filtrarPorUfs");
    liberarCidades(&so_ce);
    liberarCidades(&l);
    // Segundo layout: codigo;uf;latitude;longitude;nome
    f = fopen(arquivo, "w");
    fprintf(f, "codigo;uf;latitude;longitude;nome\n");
    fprintf(f, "1100015;RO;-12.4754500000;-62.3903000000;Alta Floresta D'Oeste\n");
    fprintf(f, "2409407;RN;-6.1029500000;-38.1583000000;Pau dos Ferros\n");
    fclose(f);
    ListaCidades b;
    verificar(carregarCidades(arquivo, &b) == 1 && b.quantidade == 2, "layout com UF na 2a coluna: lê 2 municípios");
    verificar(b.quantidade == 2 && strcmp(b.itens[0].nome, "Alta Floresta D'Oeste") == 0 && strcmp(b.itens[0].uf, "RO") == 0
              && quase(b.itens[0].longitude, -62.3903, 1e-9) && strcmp(b.itens[1].nome, "Pau dos Ferros") == 0,
              "layout com UF na 2a coluna: campos corretos (nome com apóstrofo e sem quebra de linha)");
    liberarCidades(&b);

    ListaCidades inexistente;
    verificar(carregarCidades("/tmp/nao_existe_biblioteca.csv", &inexistente) == 0, "arquivo inexistente devolve 0");
    remove(arquivo);
}

int main(void) {
    printf("==================== TESTES ====================\n");
    teste_haversine();
    teste_grafo_bfs_dijkstra();
    teste_limite_minimo();
    teste_vizinhos();
    teste_tsp();
    teste_leitura();
    printf("\nResumo: %d verificações, %d falhas.\n", total, falhas);
    printf(falhas == 0 ? "TODOS OS TESTES PASSARAM.\n" : "HÁ TESTES FALHANDO.\n");
    return falhas == 0 ? 0 : 1;
}
