#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comum.h"

#define PI 3.14159265358979323846

// ============================================================
// Distância de Haversine (grande círculo)
// ============================================================

// Calcula a distância em km entre dois pontos dados em graus.
double haversine(double lat1, double lon1, double lat2, double lon2) {
    // Converte graus para radianos
    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;
    double lambda1 = lon1 * PI / 180.0;
    double lambda2 = lon2 * PI / 180.0;

    // Diferenças entre as coordenadas
    double dphi = phi2 - phi1;
    double dlambda = lambda2 - lambda1;

    // Fórmula de Haversine
    double a = sin(dphi / 2.0) * sin(dphi / 2.0) +
               cos(phi1) * cos(phi2) * sin(dlambda / 2.0) * sin(dlambda / 2.0);
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    return RAIO_TERRA_KM * c;
}

double distanciaCidades(const Cidade *a, const Cidade *b) {
    return haversine(a->latitude, a->longitude, b->latitude, b->longitude);
}

// printf conta bytes, e letras acentuadas em UTF-8 ocupam 2 bytes. Esta função conta
// caracteres (ignora os bytes de continuação 10xxxxxx) para as colunas ficarem alinhadas.
void imprimirPreenchido(const char *texto, int largura) {
    int caracteres = 0;
    for (const unsigned char *p = (const unsigned char *) texto; *p != '\0'; p++) {
        if ((*p & 0xC0) != 0x80) {
            caracteres++;
        }
    }
    fputs(texto, stdout);
    for (int i = caracteres; i < largura; i++) {
        putchar(' ');
    }
}

// ============================================================
// Dados
// ============================================================

int carregarCidades(const char *caminho, ListaCidades *lista) {
    lista->itens = NULL;
    lista->quantidade = 0;

    FILE *arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        return 0;
    }

    int capacidade = 0;
    int ufNaSegundaColuna = 0;   // layout do arquivo, definido pelo cabeçalho
    char linha[512];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        // O cabeçalho diz qual é o layout:
        //   codigo;nome;uf;latitude;longitude   (gerado pelo coletar)
        //   codigo;uf;latitude;longitude;nome   (base dados/municipios.csv)
        if (strncmp(linha, "codigo;", 7) == 0) {
            ufNaSegundaColuna = (strncmp(linha, "codigo;uf;", 10) == 0);
            continue;
        }
        Cidade c;
        int lidos;
        if (ufNaSegundaColuna) {
            lidos = sscanf(linha, "%d;%2[^;];%lf;%lf;%127[^\n\r]",
                           &c.codigo, c.uf, &c.latitude, &c.longitude, c.nome);
        } else {
            lidos = sscanf(linha, "%d;%127[^;];%2[^;];%lf;%lf",
                           &c.codigo, c.nome, c.uf, &c.latitude, &c.longitude);
        }
        // Comentários, linhas vazias e linhas quebradas não casam com o formato e são ignorados
        if (lidos != 5) {
            continue;
        }
        if (lista->quantidade == capacidade) {
            capacidade = capacidade == 0 ? 64 : capacidade * 2;
            Cidade *novo = (Cidade *) realloc(lista->itens, (size_t) capacidade * sizeof(Cidade));
            if (novo == NULL) {
                fclose(arquivo);
                liberarCidades(lista);
                return 0;
            }
            lista->itens = novo;
        }
        lista->itens[lista->quantidade++] = c;
    }
    fclose(arquivo);
    return 1;
}

int carregarDados(const char *caminho, ListaCidades *lista) {
    if (!carregarCidades(caminho, lista)) {
        fprintf(stderr, "Erro: não foi possível abrir \"%s\".\n", caminho);
        fprintf(stderr, "Colete os dados antes com: make coletar-regiao (ou make coletar-brasil).\n");
        return 0;
    }
    if (lista->quantidade == 0) {
        fprintf(stderr, "Erro: \"%s\" não tem nenhum município.\n", caminho);
        return 0;
    }
    return 1;
}

void liberarCidades(ListaCidades *lista) {
    free(lista->itens);
    lista->itens = NULL;
    lista->quantidade = 0;
}

int indicePorCodigo(const ListaCidades *lista, int codigo) {
    for (int i = 0; i < lista->quantidade; i++) {
        if (lista->itens[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void filtrarPorUfs(const ListaCidades *origem, const char *const ufs[], int quantidadeUfs, ListaCidades *destino) {
    destino->itens = (Cidade *) malloc((size_t) (origem->quantidade > 0 ? origem->quantidade : 1) * sizeof(Cidade));
    destino->quantidade = 0;
    for (int i = 0; i < origem->quantidade; i++) {
        for (int k = 0; k < quantidadeUfs; k++) {
            if (strcmp(origem->itens[i].uf, ufs[k]) == 0) {
                destino->itens[destino->quantidade++] = origem->itens[i];
                break;
            }
        }
    }
}

// ============================================================
// Grafo
// ============================================================

static void adicionarAresta(Grafo *g, int de, int para, double peso) {
    Aresta *nova = (Aresta *) malloc(sizeof(Aresta));
    nova->destino = para;
    nova->peso = peso;
    nova->proxima = g->adj[de];   // insere no início da lista
    g->adj[de] = nova;
}

Grafo *criarGrafo(const ListaCidades *lista, double limiteKm) {
    Grafo *g = (Grafo *) malloc(sizeof(Grafo));
    g->n = lista->quantidade;
    g->arestas = 0;
    g->adj = (Aresta **) calloc((size_t) (g->n > 0 ? g->n : 1), sizeof(Aresta *));

    for (int i = 0; i < g->n; i++) {
        for (int j = i + 1; j < g->n; j++) {
            double d = distanciaCidades(&lista->itens[i], &lista->itens[j]);
            if (d <= limiteKm) {
                adicionarAresta(g, i, j, d);   // não direcionado: nos dois sentidos
                adicionarAresta(g, j, i, d);
                g->arestas++;
            }
        }
    }
    return g;
}

void destruirGrafo(Grafo *g) {
    if (g == NULL) {
        return;
    }
    for (int i = 0; i < g->n; i++) {
        Aresta *atual = g->adj[i];
        while (atual != NULL) {
            Aresta *proxima = atual->proxima;
            free(atual);
            atual = proxima;
        }
    }
    free(g->adj);
    free(g);
}

// Busca em largura. pai[v] = -2 (não visitado), -1 (origem) ou o vértice de onde v foi alcançado.
int bfs(const Grafo *g, int origem, int destino, int *pai) {
    int *fila = (int *) malloc((size_t) g->n * sizeof(int));
    int inicio = 0, fim = 0;

    for (int i = 0; i < g->n; i++) {
        pai[i] = -2;
    }
    pai[origem] = -1;
    fila[fim++] = origem;

    while (inicio < fim) {
        int u = fila[inicio++];
        if (u == destino) {
            break;
        }
        for (Aresta *a = g->adj[u]; a != NULL; a = a->proxima) {
            if (pai[a->destino] == -2) {
                pai[a->destino] = u;
                fila[fim++] = a->destino;
            }
        }
    }
    free(fila);
    return destino >= 0 && pai[destino] != -2;   // destino -1 = só explorar, sem destino
}

int contarAlcancaveis(const Grafo *g, int origem) {
    int *pai = (int *) malloc((size_t) g->n * sizeof(int));
    bfs(g, origem, -1, pai);   // destino -1: explora tudo
    int total = 0;
    for (int i = 0; i < g->n; i++) {
        if (pai[i] != -2) {
            total++;
        }
    }
    free(pai);
    return total;
}

// Dijkstra simples, O(V^2): a cada passo escolhe o vértice aberto de menor distância.
double dijkstra(const Grafo *g, int origem, int destino, int *pai) {
    double *dist = (double *) malloc((size_t) g->n * sizeof(double));
    char *fechado = (char *) calloc((size_t) g->n, 1);

    for (int i = 0; i < g->n; i++) {
        dist[i] = INFINITY;
        pai[i] = -1;
    }
    dist[origem] = 0.0;

    while (1) {
        int u = -1;
        for (int i = 0; i < g->n; i++) {
            if (!fechado[i] && dist[i] < INFINITY && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u == -1 || u == destino) {
            break;
        }
        fechado[u] = 1;
        for (Aresta *a = g->adj[u]; a != NULL; a = a->proxima) {
            if (dist[u] + a->peso < dist[a->destino]) {
                dist[a->destino] = dist[u] + a->peso;
                pai[a->destino] = u;
            }
        }
    }

    double resultado = dist[destino] < INFINITY ? dist[destino] : -1.0;
    free(dist);
    free(fechado);
    return resultado;
}

// ---------- Limite mínimo de conexão (Kruskal + union-find) ----------

typedef struct {
    int i, j;
    double d;
} LigacaoCompleta;

static int compararLigacoes(const void *x, const void *y) {
    double dx = ((const LigacaoCompleta *) x)->d;
    double dy = ((const LigacaoCompleta *) y)->d;
    return (dx > dy) - (dx < dy);
}

static int encontrar(int *conjunto, int x) {
    while (conjunto[x] != x) {
        conjunto[x] = conjunto[conjunto[x]];   // compressão de caminho
        x = conjunto[x];
    }
    return x;
}

// Considera TODAS as ligações possíveis, da menor para a maior, unindo conjuntos.
// A ligação que faz "a" e "b" ficarem no mesmo conjunto dá o menor limite que conecta os dois.
double limiteMinimoConexao(const ListaCidades *lista, int a, int b) {
    int n = lista->quantidade;
    size_t total = (size_t) n * (n - 1) / 2;
    LigacaoCompleta *ligacoes = (LigacaoCompleta *) malloc(total * sizeof(LigacaoCompleta));
    int *conjunto = (int *) malloc((size_t) n * sizeof(int));

    size_t k = 0;
    for (int i = 0; i < n; i++) {
        conjunto[i] = i;
        for (int j = i + 1; j < n; j++) {
            ligacoes[k].i = i;
            ligacoes[k].j = j;
            ligacoes[k].d = distanciaCidades(&lista->itens[i], &lista->itens[j]);
            k++;
        }
    }
    qsort(ligacoes, total, sizeof(LigacaoCompleta), compararLigacoes);

    double resultado = -1.0;
    for (size_t t = 0; t < total; t++) {
        int ra = encontrar(conjunto, ligacoes[t].i);
        int rb = encontrar(conjunto, ligacoes[t].j);
        if (ra != rb) {
            conjunto[ra] = rb;
            if (encontrar(conjunto, a) == encontrar(conjunto, b)) {
                resultado = ligacoes[t].d;
                break;
            }
        }
    }
    free(ligacoes);
    free(conjunto);
    return resultado;
}

// ============================================================
// Vizinhança (questão 7)
// ============================================================

void contarVizinhos(const ListaCidades *lista, double limiteKm, int *grau, int *outraUf) {
    int n = lista->quantidade;
    for (int i = 0; i < n; i++) {
        grau[i] = 0;
        outraUf[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // Atalho: a distância de grande círculo é sempre >= RAIO * |diferença de latitude|.
            // Se só a diferença de latitude já passa do limite, nem calcula o Haversine.
            double dlat = fabs(lista->itens[i].latitude - lista->itens[j].latitude) * PI / 180.0;
            if (RAIO_TERRA_KM * dlat > limiteKm) {
                continue;
            }
            if (distanciaCidades(&lista->itens[i], &lista->itens[j]) <= limiteKm) {
                grau[i]++;
                grau[j]++;
                if (strcmp(lista->itens[i].uf, lista->itens[j].uf) != 0) {
                    outraUf[i]++;
                    outraUf[j]++;
                }
            }
        }
    }
}

// ============================================================
// Caixeiro viajante exato (Held-Karp)
// ============================================================

// dp[máscara][j] = menor caminho que sai da cidade 0, visita exatamente as cidades da
// máscara (cidades 1..n-1 codificadas nos bits 0..n-2) e termina na cidade j+1.
double tspExato(int n, const double *d, int *rota) {
    if (n < 2 || n > 22) {
        return -1.0;
    }
    int m = n - 1;
    size_t total = (size_t) 1 << m;

    double *dp = (double *) malloc(total * (size_t) m * sizeof(double));
    signed char *anterior = (signed char *) malloc(total * (size_t) m);
    if (dp == NULL || anterior == NULL) {
        free(dp);
        free(anterior);
        return -1.0;
    }
    for (size_t i = 0; i < total * (size_t) m; i++) {
        dp[i] = INFINITY;
        anterior[i] = -1;
    }

    for (int j = 0; j < m; j++) {
        dp[((size_t) 1 << j) * m + j] = d[0 * n + (j + 1)];   // vai direto da origem até j+1
    }

    for (size_t mascara = 1; mascara < total; mascara++) {
        for (int j = 0; j < m; j++) {
            if (!(mascara & ((size_t) 1 << j))) {
                continue;
            }
            double atual = dp[mascara * m + j];
            if (atual == INFINITY) {
                continue;
            }
            for (int k = 0; k < m; k++) {
                if (mascara & ((size_t) 1 << k)) {
                    continue;
                }
                size_t nova = mascara | ((size_t) 1 << k);
                double valor = atual + d[(j + 1) * n + (k + 1)];
                if (valor < dp[nova * m + k]) {
                    dp[nova * m + k] = valor;
                    anterior[nova * m + k] = (signed char) j;
                }
            }
        }
    }

    // Fecha o ciclo: volta da última cidade para a origem
    double melhor = INFINITY;
    int ultimo = -1;
    for (int j = 0; j < m; j++) {
        double valor = dp[(total - 1) * m + j] + d[(j + 1) * n + 0];
        if (valor < melhor) {
            melhor = valor;
            ultimo = j;
        }
    }

    // Reconstrói a rota de trás para frente
    size_t mascara = total - 1;
    int j = ultimo;
    rota[0] = 0;
    rota[n] = 0;
    for (int pos = n - 1; pos >= 1; pos--) {
        rota[pos] = j + 1;
        int anteriorJ = anterior[mascara * m + j];
        mascara &= ~((size_t) 1 << j);
        j = anteriorJ;
    }

    free(dp);
    free(anterior);
    return melhor;
}
