---
name: dominance-frontier-analysis
description: Procedimento para validacao de dominadores, idom e fronteira de dominancia em CFGs.
---

# Analise de Fronteira de Dominancia

1. Construir grafo 1-based (`1..N`) armazenando `pred[u]` e `succ[u]` sem duplicidades.
2. Rodar BFS a partir do nodo `1` para determinar `alcancavel[1..N]`.
3. Resolver $D(1) = \{1\}$ e $D(n) = \{n\} \cup \bigcap_{p \in \text{pred}(n)} D(p)$ por iteracao de ponto fixo usando `Bitset`.
4. Obter $\text{idom}(n)$ como o unico $d \in D(n) \setminus \{n\}$ tal que $|D(d)| = |D(n)| - 1$.
5. Executar Cooper-Harvey-Kennedy sobre cada nodo alcancavel $b$ com $\ge 2$ predecessores alcancaveis, subindo pelos predecessores ate `idom[b]`.

