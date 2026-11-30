// Coleta os municípios pela biblioteca IBGE e guarda em um arquivo CSV (cache).
//
// Por que um cache? ibgeBuscarMunicipio faz consultas à internet para CADA município
// (para obter latitude e longitude). Com milhares de municípios, repetir isso a cada
// questão seria muito lento. A coleta roda uma vez e as questões leem o CSV.
//
// Uso:
//   ./build/coletar RN PB CE     coleta só as UFs informadas (questões 2, 3, 5 e 6)
//   ./build/coletar              coleta o Brasil inteiro (questão 7; demora bastante)
// Pode ser interrompido (Ctrl+C) e executado de novo: continua de onde parou.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "comum.h"
#include "ibge_api.h"

#define ARQUIVO_PADRAO "dados/municipios.csv"
#define TENTATIVAS 3

// Os 2 primeiros dígitos do código IBGE identificam a UF.
static const struct { int codigo; const char *sigla; } UFS[] = {
    {11, "RO"}, {12, "AC"}, {13, "AM"}, {14, "RR"}, {15, "PA"}, {16, "AP"}, {17, "TO"},
    {21, "MA"}, {22, "PI"}, {23, "CE"}, {24, "RN"}, {25, "PB"}, {26, "PE"}, {27, "AL"},
    {28, "SE"}, {29, "BA"}, {31, "MG"}, {32, "ES"}, {33, "RJ"}, {35, "SP"}, {41, "PR"},
    {42, "SC"}, {43, "RS"}, {50, "MS"}, {51, "MT"}, {52, "GO"}, {53, "DF"}
};
#define QTD_UFS 27

// Dados recebidos pela callback da listagem.
typedef struct {
    int *codigos;
    int quantidade;
    int capacidade;
} Codigos;

// Callback: guarda o código de cada município listado pela API.
static int guardarCodigo(int codigo, const char *nome, void *contexto) {
    (void) nome;
    Codigos *lista = (Codigos *) contexto;
    if (lista->quantidade == lista->capacidade) {
        lista->capacidade = lista->capacidade == 0 ? 1024 : lista->capacidade * 2;
        lista->codigos = (int *) realloc(lista->codigos, (size_t) lista->capacidade * sizeof(int));
    }
    lista->codigos[lista->quantidade++] = codigo;
    return 1;   // continua a listagem
}

// Diz se o código pertence a uma das UFs pedidas (ou a qualquer UF, se nenhuma foi pedida).
static int ufPedida(int codigo, int argc, char *argv[]) {
    if (argc <= 1) {
        return 1;
    }
    int prefixo = codigo / 100000;
    for (int i = 0; i < QTD_UFS; i++) {
        if (UFS[i].codigo == prefixo) {
            for (int k = 1; k < argc; k++) {
                if (strcmp(argv[k], UFS[i].sigla) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    // Municípios já coletados em execuções anteriores
    ListaCidades existentes;
    carregarCidades(ARQUIVO_PADRAO, &existentes);

    Codigos todos = {NULL, 0, 0};
    printf("Listando os municípios pela API do IBGE...\n");
    IbgeStatus status = ibgeListarMunicipios(guardarCodigo, &todos);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao listar municípios: %s\n", ibgeStatusMensagem(status));
        return 1;
    }
    printf("A API retornou %d municípios.\n", todos.quantidade);

    int arquivoNovo = (access(ARQUIVO_PADRAO, F_OK) != 0);
    FILE *saida = fopen(ARQUIVO_PADRAO, "a");
    if (saida == NULL) {
        fprintf(stderr, "Erro: não foi possível escrever em %s (a pasta dados/ existe?)\n", ARQUIVO_PADRAO);
        return 1;
    }
    if (arquivoNovo) {
        fprintf(saida, "codigo;uf;latitude;longitude;nome\n");   // mesmo layout de dados/municipios.csv
    }

    int alvo = 0, novos = 0, falhas = 0, jaTinha = 0;
    for (int i = 0; i < todos.quantidade; i++) {
        int codigo = todos.codigos[i];
        if (!ufPedida(codigo, argc, argv)) {
            continue;
        }
        alvo++;
        if (indicePorCodigo(&existentes, codigo) >= 0) {
            jaTinha++;
            continue;
        }

        Municipio m;
        IbgeStatus s = IBGE_ERRO_CONEXAO;
        for (int t = 0; t < TENTATIVAS && s != IBGE_OK; t++) {
            s = ibgeBuscarMunicipio(codigo, &m);
            if (s != IBGE_OK) {
                sleep(1);
            }
        }
        if (s != IBGE_OK) {
            fprintf(stderr, "Falha no município %d: %s\n", codigo, ibgeStatusMensagem(s));
            falhas++;
            continue;
        }

        fprintf(saida, "%d;%s;%.10f;%.10f;%s\n", m.codigo, m.uf, m.latitude, m.longitude, m.nome);
        fflush(saida);   // grava já, para não perder nada se for interrompido
        novos++;
        if (novos % 25 == 0) {
            fprintf(stderr, "  %d novos municípios coletados (%d de %d)...\n", novos, jaTinha + novos + falhas, alvo);
        }
    }

    fclose(saida);
    printf("Concluído: %d municípios pedidos, %d já estavam no arquivo, %d coletados agora, %d falhas.\n",
           alvo, jaTinha, novos, falhas);
    if (falhas > 0) {
        printf("Execute o comando de novo para tentar coletar os que falharam.\n");
    }

    liberarCidades(&existentes);
    free(todos.codigos);
    return falhas > 0 ? 2 : 0;
}
