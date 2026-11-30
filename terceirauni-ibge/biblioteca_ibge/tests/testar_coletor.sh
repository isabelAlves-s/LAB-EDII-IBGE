#!/bin/sh
# Testa o coletar e o q1 com a biblioteca SIMULADA (tests/mock_ibge.c), sem internet.
# Uso (na raiz do projeto): sh tests/testar_coletor.sh
set -e
RAIZ=$(pwd)
CC="gcc -std=c11 -Wall -Wextra -Wpedantic -g -I$RAIZ/include -I$RAIZ/src"
TMP=$(mktemp -d)
mkdir -p "$TMP/bin" "$TMP/dados"

$CC src/coletar.c src/comum.c tests/mock_ibge.c -o "$TMP/bin/coletar_mock" -lm
$CC src/q1_distancia.c src/comum.c tests/mock_ibge.c -o "$TMP/bin/q1_mock" -lm

falhou=0
verificar() {
    if [ "$1" = "$2" ]; then echo "  [OK] $3"; else echo "  [ERRO] $3 (esperado: $1, obtido: $2)"; falhou=1; fi
}

cd "$TMP"
echo "coletar RN PB (1a execução)"
./bin/coletar_mock RN PB > saida1.txt 2>&1 || true
verificar 5 "$(grep -c '^[0-9]' dados/municipios.csv)" "grava os 5 municípios de RN e PB (3 do RN e 2 da PB)"
verificar 0 "$(grep -c ';CE;\|;SP;' dados/municipios.csv)" "o filtro por UF exclui CE e SP"
verificar 1 "$(head -1 dados/municipios.csv | grep -c '^codigo;uf;latitude;longitude;nome$')" "cria o cabeçalho"

echo "coletar RN PB (2a execução: deve retomar sem duplicar)"
./bin/coletar_mock RN PB > saida2.txt 2>&1 || true
verificar 5 "$(grep -c '^[0-9]' dados/municipios.csv)" "não duplica linhas ao rodar de novo"
verificar 1 "$(grep -c '5 já estavam no arquivo, 0 coletados agora' saida2.txt)" "informa que os 5 já estavam no arquivo"

echo "coletar BA (município cuja consulta falha)"
set +e
./bin/coletar_mock BA > saida3.txt 2>&1
codigo=$?
set -e
verificar 2 "$codigo" "retorna 2 quando há falhas"
verificar 1 "$(grep -c '1 falhas' saida3.txt)" "informa 1 falha"

echo "coletar CE (acrescenta ao arquivo existente)"
./bin/coletar_mock CE > /dev/null 2>&1 || true
verificar 7 "$(grep -c '^[0-9]' dados/municipios.csv)" "o arquivo passa a ter 7 municípios (5 + 2 do CE)"

echo "q1 com a biblioteca simulada"
./bin/q1_mock > q1.txt
verificar 2 "$(grep -c 'Pau dos Ferros' q1.txt)" "mostra Pau dos Ferros (no cadastro e na frase da distância)"
verificar 1 "$(grep -c 'Distância (Haversine)' q1.txt)" "mostra a distância"
verificar 1 "$(grep -c 'NÃO é a' q1.txt)" "explica que não é distância por rodovias"

cd "$RAIZ"
# o CSV gerado pelo coletar deve ser lido pelos programas das questões
./build/q2_proximas "$TMP/dados/municipios.csv" > /dev/null 2>&1 && echo "  [OK] q2 lê o CSV gerado pelo coletar" || { echo "  [ERRO] q2 não leu o CSV"; falhou=1; }

rm -rf "$TMP"
[ $falhou -eq 0 ] && echo "TESTES DO COLETOR PASSARAM." || { echo "HÁ FALHAS NO COLETOR."; exit 1; }
