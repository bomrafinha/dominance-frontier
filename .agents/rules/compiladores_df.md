# Regras do Projeto — Analise de Fronteira de Dominancia

## 1. Formato de Entrada (`grafo.txt`)
- Linha 1: inteiro positivo `N` (numero de nodos, numerados de `1` a `N`).
- Proximas `N - 1` linhas validas: predecessores separados por espacos para os nodos `2..N`.
- O nodo `1` e a entrada unica do grafo e nao possui predecessores.
- Comentarios (`#`, `//`, `(...)`) e linhas em branco sao ignorados.
- `0` ou `-` isolado na linha representa ausencia de predecessores (util para nodos inalcançaveis).

## 2. Invariantes Algoritmicos
- Sempre executar BFS a partir do nodo `1` antes de calcular dominadores.
- Nodos inalcancaveis recebem `idom[u] = 0` e `D(u) = {}`, nao participando das intersecoes de dominancia nem do algoritmo de Cooper-Harvey-Kennedy.
- `DF(n)` e produzido ordenado crescentemente no formato `DF(n) = { ... }`.

## 3. Qualidade e Portabilidade
- Desacoplamento obrigatorio entre codigo-fonte e documentacao academica.
- Zero warnings em GCC/Clang (`-std=c11 -Wall -Wextra -pedantic -O2`).
- Manter LF em arquivos `.c`, `.h`, `.sh`, `.md`, `.txt` e `Makefile`, e CRLF em `.cmd`.

