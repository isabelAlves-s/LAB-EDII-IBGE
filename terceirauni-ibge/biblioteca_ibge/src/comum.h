#ifndef COMUM_H
#define COMUM_H

// Código compartilhado pelas questões da atividade:
// distância de Haversine, leitura dos dados, grafo, BFS, Dijkstra,
// conectividade mínima e caixeiro viajante exato.

#define RAIO_TERRA_KM 6371.0
#define TAM_NOME 128

// Código IBGE das cidades de referência usadas nas questões.
#define COD_PAU_DOS_FERROS 2409407
#define COD_MOSSORO 2408003
#define COD_NATAL 2408102
#define COD_JOAO_PESSOA 2507507

// Uma cidade (vértice do grafo).
typedef struct {
    int codigo;
    char nome[TAM_NOME];
    char uf[3];
    double latitude;    // em graus
    double longitude;   // em graus
} Cidade;

// Vetor dinâmico de cidades.
typedef struct {
    Cidade *itens;
    int quantidade;
} ListaCidades;

// Aresta de uma lista de adjacência (grafo não direcionado: cada ligação aparece duas vezes).
typedef struct Aresta {
    int destino;            // índice da cidade vizinha
    double peso;            // distância de Haversine em km
    struct Aresta *proxima;
} Aresta;

typedef struct {
    int n;                  // número de vértices
    int arestas;            // número de arestas (cada ligação conta 1 vez)
    Aresta **adj;           // adj[i] = lista de vizinhos da cidade i
} Grafo;

// ---------- Distância ----------
double haversine(double lat1, double lon1, double lat2, double lon2);
double distanciaCidades(const Cidade *a, const Cidade *b);

// Imprime o texto e completa com espaços até "largura" CARACTERES (alinha nomes acentuados em UTF-8).
void imprimirPreenchido(const char *texto, int largura);

// ---------- Dados ----------
// Lê o CSV de municípios. Aceita "codigo;nome;uf;latitude;longitude" (gerado pelo
// coletar) e "codigo;uf;latitude;longitude;nome" (base dados/municipios.csv); o
// cabeçalho indica qual é. Linhas inválidas e comentários (#) são ignorados.
// Devolve 1 se abriu o arquivo, 0 se não.
int carregarCidades(const char *caminho, ListaCidades *lista);
// Igual a carregarCidades, mas mostra uma mensagem de ajuda se falhar.
int carregarDados(const char *caminho, ListaCidades *lista);
void liberarCidades(ListaCidades *lista);
int indicePorCodigo(const ListaCidades *lista, int codigo);   // -1 se não achar
// Copia para "destino" só as cidades das UFs informadas (ex.: {"RN","PB"}).
void filtrarPorUfs(const ListaCidades *origem, const char *const ufs[], int quantidadeUfs, ListaCidades *destino);

// ---------- Grafo ----------
Grafo *criarGrafo(const ListaCidades *lista, double limiteKm);   // aresta se distância <= limiteKm
void destruirGrafo(Grafo *g);
// BFS: preenche pai[] (-1 = origem, -2 = não visitado). Devolve 1 se chegou ao destino.
int bfs(const Grafo *g, int origem, int destino, int *pai);
// Quantidade de vértices alcançáveis a partir de "origem" (inclui a própria origem).
int contarAlcancaveis(const Grafo *g, int origem);
// Dijkstra: preenche pai[] (-1 = origem ou inalcançável). Devolve a distância total, ou -1 se não há caminho.
double dijkstra(const Grafo *g, int origem, int destino, int *pai);
// Menor limite (km) que deixa a cidade "a" ligada à cidade "b" em um grafo com todas as
// ligações <= limite (caminho "gargalo"), calculado com Kruskal e union-find.
double limiteMinimoConexao(const ListaCidades *lista, int a, int b);

// ---------- Vizinhança (questão 7) ----------
// Para cada cidade: grau[i] = número de cidades a <= limiteKm; outraUf[i] = quantas delas são de outra UF.
void contarVizinhos(const ListaCidades *lista, double limiteKm, int *grau, int *outraUf);

// ---------- Caixeiro viajante ----------
// Programação dinâmica de Held-Karp (exata). "d" é a matriz n x n de distâncias.
// A cidade 0 é a origem. "rota" recebe n+1 posições (começa e termina em 0).
// Devolve o comprimento da melhor rota, ou -1 se n < 2 ou n > 22.
double tspExato(int n, const double *d, int *rota);

#endif
