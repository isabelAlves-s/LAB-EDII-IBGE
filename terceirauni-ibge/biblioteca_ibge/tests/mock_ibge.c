// BIBLIOTECA SIMULADA, SÓ PARA TESTE (substitui a libibge sem usar internet).
// Os dados abaixo são fictícios (exceto as coordenadas de Pau dos Ferros, copiadas do enunciado).
// Serve para testar o fluxo do coletar e do q1; NÃO produz resultados da atividade.

#include <stdio.h>
#include <string.h>

#include "ibge_api.h"

static const struct { int codigo; const char *nome; const char *uf; double lat, lon; } DADOS[] = {
    {2408003, "MOCK-Mossoro", "RN", -5.19, -37.34},
    {2409407, "Pau dos Ferros", "RN", -6.10295, -38.1583},
    {2408102, "Natal", "RN", -5.8019, -35.2227},
    {2507507, "MOCK-JoaoPessoa", "PB", -7.12, -34.86},
    {2500001, "MOCK-PB-A", "PB", -6.10, -38.45},
    {2304400, "MOCK-Fortaleza", "CE", -3.78, -38.55},
    {2300001, "MOCK-CE-A", "CE", -6.10, -38.40},
    {3550308, "MOCK-SaoPaulo", "SP", -23.55, -46.63},
    {2999999, "MOCK-QUE-FALHA", "BA", -12.0, -38.0}   // a consulta deste sempre falha
};
#define QTD (int) (sizeof(DADOS) / sizeof(DADOS[0]))

IbgeStatus ibgeBuscarMunicipio(int codigo, Municipio *m) {
    for (int i = 0; i < QTD; i++) {
        if (DADOS[i].codigo == codigo) {
            if (codigo == 2999999) {
                return IBGE_ERRO_CONEXAO;
            }
            memset(m, 0, sizeof(*m));
            m->codigo = codigo;
            snprintf(m->nome, IBGE_NOME_TAMANHO, "%s", DADOS[i].nome);
            snprintf(m->uf, IBGE_SIGLA_UF_TAMANHO, "%s", DADOS[i].uf);
            m->latitude = DADOS[i].lat;
            m->longitude = DADOS[i].lon;
            return IBGE_OK;
        }
    }
    return IBGE_ERRO_RESPOSTA;
}

IbgeStatus ibgeListarMunicipios(IbgeMunicipioCallback callback, void *contexto) {
    if (callback == NULL) {
        return IBGE_ERRO_ARGUMENTO;
    }
    for (int i = 0; i < QTD; i++) {
        if (!callback(DADOS[i].codigo, DADOS[i].nome, contexto)) {
            return IBGE_ERRO_CALLBACK;
        }
    }
    return IBGE_OK;
}

const char *ibgeStatusMensagem(IbgeStatus s) {
    switch (s) {
        case IBGE_OK: return "sucesso";
        case IBGE_ERRO_CONEXAO: return "falha ao consultar a API do IBGE";
        default: return "erro simulado";
    }
}
