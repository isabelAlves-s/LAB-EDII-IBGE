# Makefile da atividade (grafos e localização de municípios)
#
#   make                    compila tudo em build/
#   make teste              testes dos algoritmos + execução de cada questão na base de teste
#   make coletar-regiao     coleta RN, PB e CE pela API do IBGE (questões 2, 3, 5 e 6)
#   make coletar-brasil     coleta o Brasil inteiro pela API do IBGE (questão 7; demora)
#   make resultados         roda todas as questões com a base dados/municipios.csv e grava saida/
#   make clean              apaga build/

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Isrc
# O rpath faz o executável (em build/) achar lib/libibge.so; -lm é para math.h
LDLIBS = -Llib -libge -Wl,-rpath,'$$ORIGIN/../lib' -lm

PROGRAMAS = coletar q1_distancia q2_proximas q3_raio q5_rota q6_dijkstra q7_vizinhos q8_tsp testes
BINARIOS = $(addprefix build/, $(PROGRAMAS))

all: $(BINARIOS)

build:
	mkdir -p build saida dados

# Cada programa = seu .c + o código comum
build/%: src/%.c src/comum.c src/comum.h | build
	$(CC) $(CFLAGS) $< src/comum.c -o $@ $(LDLIBS)

teste: all
	./build/testes
	@echo ""
	@echo "=== Execução de cada questão na base de teste (tests/fixture_municipios.csv) ==="
	@for q in q2_proximas q3_raio q5_rota q6_dijkstra q7_vizinhos; do \
		./build/$$q tests/fixture_municipios.csv > /dev/null && echo "  [OK] $$q" || { echo "  [ERRO] $$q"; exit 1; }; \
	done
	@./build/q8_tsp saida/q8_rota.svg > /dev/null && echo "  [OK] q8_tsp"
	@echo ""
	@echo "=== Coletor e q1 com biblioteca simulada (tests/mock_ibge.c) ==="
	@sh tests/testar_coletor.sh

coletar-regiao: build/coletar
	./build/coletar RN PB CE

coletar-brasil: build/coletar
	./build/coletar

resultados: all
	@mkdir -p saida
	./build/q1_distancia dados/municipios.csv > saida/q1.txt 2>&1
	./build/q2_proximas dados/municipios.csv > saida/q2.txt 2>&1
	./build/q3_raio dados/municipios.csv > saida/q3.txt 2>&1
	./build/q5_rota dados/municipios.csv > saida/q5.txt 2>&1
	./build/q6_dijkstra dados/municipios.csv > saida/q6.txt 2>&1
	./build/q7_vizinhos dados/municipios.csv saida/q7_vizinhos.csv > saida/q7.txt 2>&1
	./build/q8_tsp saida/q8_rota.svg > saida/q8.txt 2>&1
	@echo "# Resultados da atividade" > saida/resultados.md
	@for q in 1 2 3 5 6 7 8; do \
		echo "" >> saida/resultados.md; \
		echo "## Questão $$q" >> saida/resultados.md; \
		echo '```text' >> saida/resultados.md; \
		cat saida/q$$q.txt >> saida/resultados.md; \
		echo '```' >> saida/resultados.md; \
	done
	@echo "Resultados gravados em saida/ (veja saida/resultados.md)."

clean:
	rm -rf build

.PHONY: all teste coletar-regiao coletar-brasil resultados clean
