# Funcionamento do Código — Arquitetura e Módulos (`df_engine`)

## 1. Visão Geral da Arquitetura

O projeto foi organizado em camadas modulares dentro de `df_engine/`, separando representação de conjuntos (`bitset`), leitura e validação de entrada (`graph_parser`), algoritmos de análise sobre o CFG (`dominance`), formatação/persistência (`io_formatter`) e orquestração da CLI (`main`).

```mermaid
flowchart LR
    A["Arquivo grafo.txt"] --> B["graph_parser.c<br/>GrafoFluxo (pred / succ)"]
    B --> C["dominance.c<br/>1. BFS Alcancaveis<br/>2. Dominadores D(n)<br/>3. Dominador Imediato idom(n)<br/>4. Fronteira DF(n)"]
    C --> D["bitset.c<br/>Operacoes O(N/64)"]
    C --> E["io_formatter.c<br/>Console + Arquivo de Saida"]
```

---

## 2. Estruturas de Dados Principais (`include/common.h`)

### `Bitset`
Conjunto dinâmico de bits baseado em vetor contíguo de `uint64_t`:
- `num_bits`: quantidade lógica de elementos representáveis ($N$).
- `num_palavras`: $\lceil N / 64 \rceil$.
- `palavras`: vetor alocado com `calloc`.
- O nodo `k` (1-based, $1 \le k \le N$) é mapeado para o bit `k - 1`, localizado na palavra `(k - 1) / 64` e deslocamento `(k - 1) % 64`.
- A contagem de bits ativos (`bitset_contar`) usa algoritmo SWAR (*SIMD Within A Register*) sobre `uint64_t` puro em ISO C11, sem depender de extensões de compilador como `__builtin_popcountll`.

### `GrafoFluxo`
Representação indexada de `1` até `num_nodos` (vetores com `num_nodos + 1` posições):
- `pred[u]`: lista dinâmica deduplicada (`ListaInt`) dos predecessores do nodo `u`.
- `succ[u]`: lista dinâmica deduplicada dos sucessores de `u` (construída automaticamente enquanto as linhas de predecessores são lidas, essencial para a busca em largura a partir do nodo `1`).

### `AnaliseDominancia`
Consolida os artefatos intermediários e finais para cada nodo $u \in [1, N]$:
- `alcancavel[u]`: booleano indicando se existe caminho direcionado do nodo `1` até `u`.
- `dominadores[u]`: `Bitset` representando $D(u)$.
- `idom[u]`: identificador do dominador imediato de `u` (`0` para `u = 1` ou para nodos inalcançáveis).
- `fronteira[u]`: `Bitset` representando $\text{DF}(u)$.
- `iteracoes_dominadores`: contador de passadas até a convergência de $D(u)$.

---

## 3. Fluxo de Execução dos Algoritmos (`src/dominance.c`)

### Etapa 1 — Alcançabilidade (`dom_calcular_alcancaveis`)
Executa uma busca em largura (BFS) iniciando em `1` usando `grafo->succ`. Qualquer nodo não atingido recebe `alcancavel[u] = false` e fica isolado das etapas seguintes.

### Etapa 2 — Conjuntos de Dominadores (`dom_calcular_dominadores`)
Implementa a equação iterativa de ponto fixo sobre bitsets:
- $D(1) = \{1\}$.
- Para todo nodo alcançável $u \in [2, N]$, inicializa-se $D(u)$ com o conjunto completo dos nodos alcançáveis.
- Em cada iteração, atualiza-se:
  $$D(u) = \{u\} \cup \bigcap_{p \in \text{pred}(u),\, p \text{ alcançável}} D(p)$$
- O processo encerra quando nenhuma alteração ocorre em uma passagem completa sobre $[2, N]$.

### Etapa 3 — Dominador Imediato (`dom_calcular_idom`)
Pela propriedade estrutural da dominância, o conjunto $D(u)$ forma uma cadeia linear estrita da raiz `1` até `u`. Portanto, se $|D(u)| = k$ (com $k \ge 2$), o dominador imediato $\text{idom}(u)$ é unicamente o nodo $d \in D(u) \setminus \{u\}$ cuja cardinalidade $|D(d)|$ é exatamente $k - 1$. Isso evita múltiplos testes de ancestralidade mantendo o código enxuto e exato.

### Etapa 4 — Fronteira de Dominância (`dom_calcular_fronteira`)
Implementa diretamente o algoritmo de **Cooper, Harvey e Kennedy**:
1. Inicializa $\text{DF}(i) = \emptyset$ para todo $i \in [1, N]$.
2. Para cada nodo alcançável $b \in [2, N]$:
   - Conta quantos predecessores alcançáveis $b$ possui.
   - Se possuir **ao menos 2** predecessores alcançáveis (ponto de junção / *join node*):
     - Para cada predecessor alcançável $p \in \text{pred}(b)$:
       - Define `runner = p`.
       - Enquanto `runner != 0` e `runner != idom[b]`:
         - Insere `b` em $\text{DF}(\text{runner})$.
         - Avança na árvore de dominadores: `runner = idom[runner]`.

---

## 4. Parser e Segurança de Memória (`src/graph_parser.c`)

- **Leitura de linhas sem limite fixo**: `ler_linha_dinamica` expande o buffer automaticamente via `realloc`, suportando listas muito grandes de predecessores.
- **Normalização**: elimina `\r` e `\n` e trunca comentários em `#`, `//` ou `(`.
- **Validação estrita**: usa `strtol` com verificação de `errno == ERANGE` e caracteres residuais, garantindo que todos os nodos estejam em $[1, N]$ e que o arquivo contenha exatamente $1 + (N - 1)$ linhas úteis.
- **Limpeza em erro**: em qualquer falha de formato, I/O ou alocação, todas as listas e bitsets parcialmente alocados são liberados antes do retorno.

