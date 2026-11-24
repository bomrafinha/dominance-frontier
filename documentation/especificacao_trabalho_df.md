# Especificação Técnica — Análise de Fronteira de Dominância

## 1. Objetivo

Desenvolver um utilitário de linha de comando em C padrão ISO C11 (`df_engine`) capaz de carregar a estrutura de um Grafo de Fluxo de Controle (CFG) descrita por listas de predecessores, calcular as relações de dominância a partir do nodo inicial `1` e gerar um arquivo de saída listando a **Fronteira de Dominância (`DF`)** de cada nodo do grafo.

---

## 2. Formato do Arquivo de Entrada (`grafo.txt`)

- **Codificação e Quebras de Linha**: Texto ASCII/UTF-8, tolerando tanto LF (`\n`) quanto CRLF (`\r\n`).
- **Primeira linha válida**: Um único inteiro positivo $N \ge 1$ indicando a quantidade total de nodos do grafo.
- **Linhas subsequentes ($N - 1$ linhas válidas)**: Cada linha descreve os predecessores de um nodo em ordem crescente, começando pelo **nodo `2`** até o **nodo `N`**.
  - O **nodo `1`** é sempre o ponto de entrada único e não possui lista de predecessores no arquivo.
  - Em cada linha de predecessores, os identificadores são inteiros no intervalo fechado $[1, N]$ separados por espaços ou tabulações.
- **Tolerância a Comentários e Linhas em Branco**:
  - Linhas vazias ou compostas apenas por espaços em branco são ignoradas.
  - Comentários iniciados por `#`, `//` ou `(` (como anotações explicativas ao lado dos números) são ignorados até o final da linha.
  - Para representar um nodo sem predecessores (por exemplo, um nodo desconectado/inalcançável para testes de borda), aceita-se `-` ou `0` isolado na linha.
- **Validações Obrigatórias**:
  - Rejeitar arquivos vazios ou com $N < 1$.
  - Rejeitar arquivos incompletos (menos de $N - 1$ linhas de predecessores) ou com linhas excedentes além de $N$.
  - Rejeitar tokens não inteiros ou identificadores fora de $[1, N]$.
  - Deduplicar predecessores repetidos na mesma linha.

---

## 3. Formato do Arquivo de Saída

O arquivo gerado lista, em ordem crescente de `1` até `N`, a fronteira de dominância de cada nodo:

```text
DF(1) = { }
DF(2) = { }
DF(3) = { 3 }
DF(4) = { }
```

Quando a fronteira possui dois ou mais nodos, os identificadores são exibidos em ordem crescente separados por vírgula e espaço:

```text
DF(5) = { 4, 5, 12, 13 }
```

No terminal (`stdout`), o programa exibe ainda um relatório auxiliar contendo o total de nodos, quantidade de nodos alcançáveis, iterações até convergência de $D(n)$, lista de predecessores, conjunto de dominadores $D(n)$, dominador imediato $\text{idom}(n)$ e $\text{DF}(n)$.

---

## 4. Requisitos de Engenharia e Portabilidade

1. **Padrão C11 estrito**: compilação limpa com `-std=c11 -Wall -Wextra -pedantic -O2` sem nenhum *warning*.
2. **Escalabilidade**: utilização de `Bitset` dinâmico (`uint64_t *`), suportando grafos de tamanho arbitrário sem limite fixo de 64 nodos.
3. **Resiliência a Grafos Desconectados**: execução prévia de BFS a partir do nodo `1` para isolar eventuais nodos inalcançáveis, evitando corrupção das interseções de $D(n)$ e evitando ciclos infinitos na subida de `idom`.
4. **Gestão de Memória**: ausência completa de vazamentos (*leaks*) e desalocação limpa em todos os fluxos de retorno (incluindo erros de formato/I/O).
5. **Desacoplamento Código vs. Documentação**: código-fonte (`df_engine/`) e scripts mantidos estritamente como projeto técnico independente; contextualização acadêmica concentrada em `documentation/` e `README.md`.

