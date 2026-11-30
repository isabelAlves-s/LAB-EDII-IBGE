# Relatório da atividade: grafos e localização de municípios

## 0. Resumo dos resultados

Todas as questões do enunciado (1, 2, 3, 5, 6, 7 e 8; o enunciado não tem a questão 4) foram executadas. Os resultados abaixo saem de `make resultados` e estão detalhados nas seções 3 e 4.

| Questão | Resultado principal |
|---|---|
| 1. Pau dos Ferros × Mossoró | **135,86 km** em linha reta |
| 2. 10 cidades mais próximas de Pau dos Ferros | de Francisco Dantas/RN (9,38 km) a Taboleiro Grande/RN (22,96 km) |
| 3. A até 100 km de Mossoró e de Pau dos Ferros | **8 municípios** do RN |
| 5. Rota Pau dos Ferros → Natal (ligações de 20 km) | **não existe** rota |
| 6. Menor rota Pau dos Ferros → João Pessoa (30 km) | **391,06 km** em 18 trechos |
| 7. Município com mais vizinhos por UF (15 km) | tabela na seção 3 e 380 linhas em `saida/q7_vizinhos.csv` |
| 8. Caixeiro viajante (19 municípios do RN) | **993,81 km** (rota ótima) |

## 1. De onde vêm os dados e como foi executado

- **Base de municípios.** As Questões 1 a 7 usam `dados/municipios.csv`, com **5571 registros** (código, UF, latitude, longitude e nome). Esse arquivo veio da versão da atividade enviada como base (`atividade03-ibge`) e **não foi coletado por mim**: segundo o `dados/README.md` dela, código, nome e UF vieram da API de Localidades do IBGE e as coordenadas foram calculadas como o centro da caixa envolvente das malhas municipais do IBGE (o mesmo método da `libibge`), e o município Boa Esperança do Norte (MT) foi preenchido com a malha de um espelho no GitHub, por faltar no lote da API.
- **Ambiente sem internet.** O ambiente onde o código foi executado não tem acesso à internet, então a `libibge.so` não pôde ser usada aqui. A Questão 1 roda em **modo offline** (lê os dois municípios do CSV). Com internet, `./build/q1_distancia` (sem argumentos) consulta os dois municípios pela biblioteca, como o enunciado descreve. O programa `coletar` (que usa `ibgeListarMunicipios` e `ibgeBuscarMunicipio`) foi testado apenas com uma biblioteca simulada.
- **Coordenadas.** São o centro da caixa envolvente do município, **não a sede da cidade**. Isso vale para todos os resultados. Se o IBGE atualizar as malhas, os valores podem mudar levemente.

Como reproduzir (GCC e `make`; não precisa de internet para as Questões 1 a 8 com a base incluída):

```bash
make                   # compila tudo em build/
make teste             # testes dos algoritmos e do fluxo do coletor
make resultados        # roda as questões e grava saida/qN.txt, saida/q7_vizinhos.csv e saida/resultados.md
make coletar-regiao    # (opcional, com internet) atualiza a base de RN, PB e CE pela libibge
make coletar-brasil    # (opcional, com internet) atualiza a base do Brasil inteiro
```

## 2. Metodologia comum

- **Distância:** fórmula de Haversine com `R = 6371 km` (`haversine` em `src/comum.c`). Ela reproduz o exemplo do enunciado (Natal × Pau dos Ferros = **326,38 km**), o que está nos testes.
- **Grafo:** lista de adjacência (`Grafo`, `Aresta`), não direcionado, com aresta quando a distância é **menor ou igual** ao limite. O peso é a distância de Haversine.
- **Filtro por estado:** pelo campo UF do CSV.
- **Estruturas:** `Cidade` (vértice), `ListaCidades` (vetor dinâmico) e, na Questão 2, pares município–distância ordenados com `qsort`.

## 3. Resultados por questão

### Questão 1: distância entre Pau dos Ferros e Mossoró

| Município | UF | Código IBGE | Latitude | Longitude |
|---|---|---:|---:|---:|
| Pau dos Ferros | RN | 2409407 | -6,102950 | -38,158300 |
| Mossoró | RN | 2408003 | -5,185750 | -37,347100 |

**Distância de grande círculo (Haversine): 135,86 km.** Esse valor é o menor caminho sobre a superfície da Terra entre os dois pontos ("em linha reta"); **não** é a distância por rodovias, que é maior porque as estradas não seguem a linha reta. Além disso, as coordenadas são o centro da caixa envolvente de cada município, e não a sede.

### Questão 2: 10 cidades mais próximas de Pau dos Ferros

Foram comparados os 574 municípios de RN, PB e CE, sem incluir Pau dos Ferros, ordenados pela distância.

| Posição | Município | UF | Código IBGE | Distância (km) |
|---:|---|---|---:|---:|
| 1 | Francisco Dantas | RN | 2403905 | 9,38 |
| 2 | São Francisco do Oeste | RN | 2411908 | 12,58 |
| 3 | Rafael Fernandes | RN | 2410504 | 13,21 |
| 4 | Encanto | RN | 2403301 | 16,80 |
| 5 | Portalegre | RN | 2410207 | 17,13 |
| 6 | Serrinha dos Pintos | RN | 2413557 | 18,87 |
| 7 | Ereré | CE | 2304277 | 19,31 |
| 8 | Marcelino Vieira | RN | 2407302 | 19,84 |
| 9 | Água Nova | RN | 2400406 | 20,94 |
| 10 | Taboleiro Grande | RN | 2413805 | 22,96 |

### Questão 3: a até 100 km de Mossoró e de Pau dos Ferros

Entre os 167 municípios do RN, entram só os que estão a no máximo 100 km das **duas** cidades ao mesmo tempo.

| Município | Até Mossoró (km) | Até Pau dos Ferros (km) |
|---|---:|---:|
| Apodi | 75,67 | 61,85 |
| Campo Grande | 79,22 | 96,03 |
| Caraúbas | 70,67 | 72,90 |
| Felipe Guerra | 52,18 | 83,70 |
| Itaú | 94,38 | 41,73 |
| Janduís | 91,14 | 76,38 |
| Olho d'Água do Borges | 97,06 | 51,31 |
| Severiano Melo | 95,15 | 41,94 |

**Quantidade de municípios encontrados: 8.** As cidades de referência não entram: Mossoró e Pau dos Ferros estão a 135,86 km uma da outra, mais que os 100 km do critério.

### Questão 5: existe rota entre Pau dos Ferros e Natal?

Grafo do RN com 167 vértices e 318 arestas (ligações de até 20 km), e busca em largura (BFS) a partir de Pau dos Ferros.

**Resultado: não existe rota.** As conexões de até 20 km não são suficientes para ligar Pau dos Ferros a Natal. A partir de Pau dos Ferros só se alcançam 40 municípios (contando ele mesmo) e, a partir de Natal, 69: o grafo fica dividido em várias partes. Como observação adicional, calculando o menor limite que liga as duas cidades dentro do RN (árvore geradora mínima com union-find), o valor é **23,23 km**; com ligações de até esse valor passaria a existir rota.

### Questão 6: menor rota entre Pau dos Ferros e João Pessoa

Grafo de RN, CE e PB com 574 vértices e 2368 arestas (ligações de até 30 km, inclusive entre estados), e algoritmo de Dijkstra.

| Etapa | Município | UF | Trecho (km) |
|---:|---|---|---:|
| 0 | Pau dos Ferros (partida) | RN | - |
| 1 | Antônio Martins | RN | 29,05 |
| 2 | Catolé do Rocha | PB | 26,66 |
| 3 | São Bento | PB | 28,82 |
| 4 | Serra Negra do Norte | RN | 19,25 |
| 5 | São João do Sabugi | RN | 23,29 |
| 6 | Várzea | PB | 17,51 |
| 7 | São José do Sabugi | PB | 26,13 |
| 8 | Equador | RN | 18,73 |
| 9 | São Vicente do Seridó | PB | 23,95 |
| 10 | Olivedos | PB | 22,60 |
| 11 | Pocinhos | PB | 19,96 |
| 12 | Montadas | PB | 17,46 |
| 13 | Matinhas | PB | 19,11 |
| 14 | Juarez Távora | PB | 22,08 |
| 15 | Gurinhém | PB | 14,16 |
| 16 | Riachão do Poço | PB | 16,47 |
| 17 | Cruz do Espírito Santo | PB | 20,12 |
| 18 | João Pessoa | PB | 25,69 |

**Distância total: 391,06 km, em 18 trechos.** O maior trecho mede 29,05 km, ou seja, o limite de 30 km foi suficiente. A rota cruza a divisa entre RN e PB. Como observação adicional, o menor limite que apenas conecta as duas cidades é **19,72 km**, mas uma rota que só exige ligações curtas não é a de menor distância total; o Dijkstra minimiza a soma dos quilômetros.

### Questão 7: município com mais vizinhos por UF (ligações de até 15 km)

Grafo com os 5571 municípios do Brasil, uma aresta entre cidades a no máximo 15 km (inclusive entre UFs). O grau de uma cidade é a quantidade de vizinhos. Para cada UF, a tabela mostra o maior grau e quantos municípios o atingem (empates); em UFs onde o maior grau é 0, todos os municípios empatam.

| UF | Grau máximo | Municípios com esse grau | Exemplo (vizinhos de outra UF) |
|---|---:|---:|---|
| AC | 0 | 22 | todos os municípios da UF |
| AL | 4 | 13 | Belém (0) |
| AP | 1 | 2 | Itaubal (0) |
| AM | 1 | 1 | Nhamundá (1) |
| BA | 5 | 3 | Cruz das Almas (0) |
| CE | 3 | 4 | Acarape (0) |
| DF | 0 | 1 | Brasília (0) |
| ES | 3 | 3 | Apiacá (1) |
| GO | 4 | 1 | Nova Veneza (0) |
| MA | 2 | 13 | Bernardo do Mearim (0) |
| MT | 0 | 142 | todos os municípios da UF |
| MS | 0 | 79 | todos os municípios da UF |
| MG | 6 | 2 | Guarará (0) |
| PA | 3 | 1 | Ananindeua (0) |
| PB | 8 | 3 | Lagoa de Dentro (0) |
| PR | 4 | 6 | Doutor Camargo (0) |
| PE | 6 | 1 | Igarassu (0) |
| PI | 5 | 1 | Lagoinha do Piauí (0) |
| RJ | 5 | 1 | Mesquita (0) |
| RN | 8 | 1 | Luís Gomes (3) |
| RS | 9 | 4 | Bom Princípio (0) |
| RO | 0 | 52 | todos os municípios da UF |
| RR | 0 | 15 | todos os municípios da UF |
| SC | 8 | 2 | Bom Jesus do Oeste (0) |
| SP | 7 | 4 | Carapicuíba (0) |
| SE | 7 | 1 | Divina Pastora (0) |
| TO | 2 | 2 | Combinado (1) |

O arquivo `saida/q7_vizinhos.csv` tem as 380 linhas (uma por município empatado) com UF, município, código IBGE, número de vizinhos e quantos são de outra UF. Os casos com vizinhos de outra UF aparecem, por exemplo, em Luís Gomes (RN, 8 vizinhos, 3 de outra UF), Nhamundá (AM), Apiacá (ES) e Combinado (TO).

### Questão 8: caixeiro viajante (19 municípios do RN iniciados por A ou B)

Grafo completo com os 19 municípios do enunciado e solução **exata** por Held-Karp (programação dinâmica, O(2ⁿ·n²)), viável para n = 19. Partindo de Acari, a rota de menor distância que visita todos exatamente uma vez e retorna a Acari tem **993,81 km** (distância geográfica, Haversine).

| Ordem | Município | Código IBGE | Trecho desde a cidade anterior (km) |
|---:|---|---:|---:|
| 1 | Acari | 2400109 | origem |
| 2 | Bodó | 2401651 | 56,67 |
| 3 | Barcelona | 2401503 | 56,22 |
| 4 | Brejinho | 2401800 | 65,52 |
| 5 | Baía Formosa | 2401404 | 43,86 |
| 6 | Arez | 2401206 | 30,33 |
| 7 | Bom Jesus | 2401701 | 47,92 |
| 8 | Bento Fernandes | 2401602 | 42,94 |
| 9 | Angicos | 2400802 | 80,82 |
| 10 | Afonso Bezerra | 2400307 | 22,97 |
| 11 | Alto do Rodrigues | 2400703 | 16,26 |
| 12 | Assú | 2400208 | 44,81 |
| 13 | Areia Branca | 2401107 | 63,45 |
| 14 | Baraúna | 2401453 | 69,37 |
| 15 | Apodi | 2401008 | 66,29 |
| 16 | Água Nova | 2400406 | 81,40 |
| 17 | Alexandria | 2400505 | 40,48 |
| 18 | Antônio Martins | 2400901 | 18,38 |
| 19 | Almino Afonso | 2400604 | 19,93 |
| ret. | Acari | 2400109 | 126,18 (retorno a Acari) |

**Distância total: 993,81 km.** Para comparação, a heurística do vizinho mais próximo dá 1142,58 km.

**Como sabemos que é a menor possível.** Held-Karp considera todas as ordens de forma implícita e garante o ótimo. O resultado foi conferido por uma implementação independente (outro código, em Python/NumPy), que também obteve 993,8121 km, e o `testes.c` compara o Held-Karp com força bruta em instâncias de 4, 7 e 9 cidades.

**Mapa.** O programa gera `saida/q8_rota.svg` (abra no navegador): pontos numerados na ordem de visita, setas nos trechos e barra de escala de 20 km, sem mapa de fundo. Os pontos, na ordem da rota (latitude,longitude), para traçar manualmente no Google Maps:

1. Acari: `-6.423950,-36.639350`
2. Bodó: `-5.954100,-36.440700`
3. Barcelona: `-5.985350,-35.933300`
4. Brejinho: `-6.215850,-35.387900`
5. Baía Formosa: `-6.419300,-35.047900`
6. Arez: `-6.195250,-35.204450`
7. Bom Jesus: `-6.005900,-35.593800`
8. Bento Fernandes: `-5.670900,-35.786900`
9. Angicos: `-5.642400,-36.516700`
10. Afonso Bezerra: `-5.484150,-36.650150`
11. Alto do Rodrigues: `-5.342750,-36.687700`
12. Assú: `-5.592250,-37.005600`
13. Areia Branca: `-5.021650,-37.004300`
14. Baraúna: `-5.081900,-37.627650`
15. Apodi: `-5.628800,-37.865950`
16. Água Nova: `-6.208850,-38.314950`
17. Alexandria: `-6.365650,-37.984400`
18. Antônio Martins: `-6.213250,-37.920050`
19. Almino Afonso: `-6.156850,-37.748900`
20. Acari: `-6.423950,-36.639350`

**Distância geográfica × distância por estradas.** O valor de 993,81 km soma segmentos em linha reta entre pares consecutivos de cidades (grande círculo, com Haversine, a partir do centro da caixa envolvente de cada município). A distância do Google Maps segue as rodovias, que contornam relevo e não ligam as cidades em linha reta, e usa a localização da sede ou do ponto de referência de cada cidade; por isso o valor rodoviário é maior. Além disso, a ordem ótima em linha reta pode não ser a ordem ótima por estrada.

**Distância rodoviária no Google Maps:** _preencher após traçar a rota_ (o Google Maps limita a quantidade de paradas; pode ser necessário traçar em partes ou usar o Meu Maps).

## 4. Conferência com uma versão de referência

Os resultados foram comparados com os de uma versão da atividade já respondida (`atividade03-ibge`, enviada como base). **O código e o relatório dessa versão não foram reutilizados**: o código deste projeto é independente, e dela foram usados apenas a base de dados e os valores finais para conferência. O grupo decide se mantém esta seção no relatório entregue.

| Questão | Conferência |
|---|---|
| 1 | Mesma distância: 135,86 km. |
| 2 | Mesmas 10 cidades, na mesma ordem e com as mesmas distâncias. |
| 3 | Mesmos 8 municípios e mesmas distâncias. |
| 5 | Mesmo resultado: sem rota com ligações de 20 km. |
| 6 | Mesma rota (mesmas cidades e trechos): 18 trechos e 391,06 km. |
| 7 | As 380 linhas do CSV são idênticas como conjunto (UF, município, código, vizinhos, outra UF); só muda a ordem das UFs. |
| 8 | Mesmo circuito percorrido no sentido oposto (mesmos 19 trechos), com 993,81 km. |

## 5. Verificações realizadas

- `make teste`: 35 verificações dos algoritmos (Haversine contra o exemplo do enunciado, grafo, BFS, Dijkstra, limite mínimo, contagem de vizinhos, Held-Karp contra força bruta, leitura dos dois layouts de CSV), execução de cada questão em uma base de teste pequena (`tests/fixture_municipios.csv`, que mistura municípios reais do enunciado com linhas **fictícias** e não produz resultados da atividade) e testes do fluxo do `coletar` e da Questão 1 com uma biblioteca **simulada** (`tests/mock_ibge.c`).
- Todos os programas foram executados com AddressSanitizer e UndefinedBehaviorSanitizer, inclusive sobre a base real, sem erros. Isso já havia encontrado e corrigido um erro real (leitura fora do vetor em `bfs` quando chamada com destino `-1`).
- A execução completa de `make resultados` (todas as questões, com 5.571 municípios) leva menos de 1 segundo.

## 6. Perguntas prováveis na apresentação

- **Por que Haversine e não a distância euclidiana nas coordenadas?** Latitude e longitude são ângulos na esfera; um grau de longitude vale menos quilômetros quanto mais perto dos polos. Haversine calcula a distância sobre a esfera.
- **Por que `atan2(sqrt(a), sqrt(1-a))`?** Evita a perda de precisão do `asin` para distâncias muito pequenas ou muito grandes.
- **Qual a diferença entre BFS e DFS aqui, e por que BFS?** Ambas dizem se existe rota. A BFS acha o caminho com menos cidades; a DFS acha algum caminho, geralmente longo. Em ambas o custo é O(V + A).
- **Por que Dijkstra funciona neste grafo?** Os pesos (distâncias) são sempre não negativos. A versão usada é O(V²), suficiente para algumas centenas de vértices (574 na Questão 6).
- **O que acontece na Questão 6 se não houver caminho com 30 km?** O programa informa isso e calcula, com Kruskal e union-find, o menor limite que liga as duas cidades. Neste caso havia caminho.
- **Por que `<=` e não `<` no limite?** O enunciado diz "no máximo" e "de, no máximo", então a distância igual ao limite entra.
- **Na Questão 7, por que tantos municípios aparecem em algumas UFs?** Quando o maior grau da UF é 0, todos os municípios empatam, e o enunciado pede que os empates sejam mostrados.
- **Como funciona o atalho na Questão 7?** A distância de grande círculo é sempre maior ou igual a `R × |Δlatitude|`; se só isso já passa de 15 km, o Haversine nem é calculado.
- **Como o Held-Karp funciona e quanto custa?** `dp[subconjunto][fim]` guarda o menor caminho que sai da origem, visita exatamente o subconjunto e termina em `fim`. São 2¹⁸ subconjuntos × 18 finais × 18 transições, cerca de 85 milhões de operações.
- **Por que não força bruta?** 18! ≈ 6,4 quatrilhões de ordens, inviável.
- **A coordenada é a sede da cidade?** Não: é o centro da caixa envolvente da malha municipal, que pode ficar longe da sede.

## 7. Limitações

- A base de dados veio da versão enviada como base e não foi recoletada aqui; a `libibge` não foi exercitada neste ambiente (sem internet).
- As distâncias dependem das coordenadas aproximadas (centro da caixa envolvente), e não das sedes das cidades.
- A Questão 8 usa distância em linha reta, como pede o enunciado; ela não representa o percurso por estradas, e a distância rodoviária do Google Maps ficou para ser preenchida.
