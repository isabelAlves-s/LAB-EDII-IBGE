// Questão 1: distância entre Pau dos Ferros (2409407) e Mossoró (2408003).
//
// Sem argumentos: consulta os dois municípios com ibgeBuscarMunicipio (precisa de internet).
// Com um arquivo CSV: lê os mesmos municípios do arquivo (modo offline).
// Uso: ./build/q1_distancia [dados/municipios.csv]

#include <stdio.h>
#include <string.h>

#include "comum.h"
#include "ibge_api.h"

// Consulta um município pela biblioteca do IBGE e copia para uma Cidade.
static int buscarNaBiblioteca(int codigo, Cidade *c) {
    Municipio m;
    IbgeStatus status = ibgeBuscarMunicipio(codigo, &m);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar %d: %s\n", codigo, ibgeStatusMensagem(status));
        return 0;
    }
    c->codigo = m.codigo;
    snprintf(c->nome, TAM_NOME, "%s", m.nome);
    snprintf(c->uf, sizeof(c->uf), "%s", m.uf);
    c->latitude = m.latitude;
    c->longitude = m.longitude;
    return 1;
}

// Procura um município no arquivo CSV.
static int buscarNoArquivo(const ListaCidades *lista, int codigo, Cidade *c) {
    int i = indicePorCodigo(lista, codigo);
    if (i < 0) {
        fprintf(stderr, "Erro: município %d não está no arquivo.\n", codigo);
        return 0;
    }
    *c = lista->itens[i];
    return 1;
}

static void mostrar(const Cidade *c) {
    printf("Município: %s (%s)\n", c->nome, c->uf);
    printf("  Código IBGE: %d\n", c->codigo);
    printf("  Latitude:    %.6f\n", c->latitude);
    printf("  Longitude:   %.6f\n", c->longitude);
}

int main(int argc, char *argv[]) {
    Cidade a, b;
    int ok;
    ListaCidades lista = {NULL, 0};

    if (argc > 1) {
        ok = carregarDados(argv[1], &lista) &&
             buscarNoArquivo(&lista, COD_PAU_DOS_FERROS, &a) &&
             buscarNoArquivo(&lista, COD_MOSSORO, &b);
    } else {
        ok = buscarNaBiblioteca(COD_PAU_DOS_FERROS, &a) && buscarNaBiblioteca(COD_MOSSORO, &b);
    }
    if (!ok) {
        liberarCidades(&lista);
        return 1;
    }

    printf("=== Questão 1: distância entre duas cidades ===\n");
    printf("(dados: %s)\n\n", argc > 1 ? argv[1] : "biblioteca IBGE");
    mostrar(&a);
    mostrar(&b);

    double d = distanciaCidades(&a, &b);
    printf("\nDistância (Haversine) entre %s e %s: %.2f km\n", a.nome, b.nome, d);
    printf("\nObservação: este valor é a distância de grande círculo, isto é, o menor caminho\n");
    printf("sobre a superfície da Terra entre os dois pontos (\"em linha reta\"). Ele NÃO é a\n");
    printf("distância por rodovias, que é maior porque as estradas não seguem a linha reta.\n");
    printf("Além disso, as coordenadas são o centro da caixa envolvente do município, e não\n");
    printf("a sede da cidade.\n");

    liberarCidades(&lista);
    return 0;
}
