# Atividade 03

Esta pasta contém uma biblioteca em C para consultar municípios brasileiros usando a API do IBGE.

## Conteúdo

- `src/`: código-fonte e cabeçalho da biblioteca;
- `sample/`: exemplo de programa que utiliza a biblioteca;
- `docs/`: instruções de uso, fluxogramas e descrição da atividade;
- `Makefile`: comandos para compilar o projeto;
- `biblioteca_ibge.zip`: pacote compactado da biblioteca.

Para mais informações, consulte os arquivos dentro de `docs/`.

## Ordem de leitura

1. `docs/COMO_USAR.md`: explica como compilar, instalar e utilizar a biblioteca IBGE em um programa C.
2. `docs/atividade.md`: apresenta a atividade proposta, suas regras e os exercícios envolvendo municípios, grafos e rotas.

## Aulas Gravadas

1. Teoria dos Grafos:
https://drive.google.com/file/d/1zzpTYdiXKSrrPTyshcbp9caAmzQJMXLF/view

2. Instruções iniciais do trabalho:
https://drive.google.com/file/d/1-zm0U9U642zVm85986OY5losHHhoe2qD/view?usp=sharing

3. Apresentação do trabalho e da biblioteca:
https://drive.google.com/file/d/18eWbVprSUcqOBNfs430Zs6SppyGp7hgD/view?usp=sharing

## Resolução da atividade

O código das questões está em `src/` (`q1_distancia.c` ... `q8_tsp.c`, mais `comum.c` com Haversine, grafo, BFS, Dijkstra e caixeiro viajante).
A base de municípios (`dados/municipios.csv`, 5.571 registros) está incluída, então tudo roda **sem internet**.
O relatório com a metodologia e os resultados está em `docs/relatorio.md`; as saídas de cada questão ficam em `saida/`.

~~~bash
make                   # compila tudo em build/
make teste             # testes (não precisam de internet)
make resultados        # roda as questões 1 a 8 e grava saida/resultados.md
make coletar-regiao    # (opcional, com internet) atualiza RN, PB e CE pela libibge
make coletar-brasil    # (opcional, com internet) atualiza o Brasil inteiro
~~~

Com internet, `./build/q1_distancia` (sem argumentos) consulta Pau dos Ferros e Mossoró direto pela `libibge`.
