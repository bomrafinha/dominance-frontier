# Relatório Técnico do Projeto — Fronteira de Dominância

## 1. Fundamentação Teórica

Em compiladores modernos baseados na forma **SSA (*Static Single Assignment*)**, a inserção mínima de funções $\phi$ (*phi-nodes*) em pontos de convergência de fluxo depende diretamente do conceito de **Fronteira de Dominância**.

Sejam dois nodos $d$ e $n$ de um Grafo de Fluxo de Controle com entrada única $n_0 = 1$:

1. **Dominância ($d \text{ dom } n$)**: $d$ domina $n$ se todo caminho do nodo inicial $1$ até $n$ passa obrigatoriamente por $d$. Todo nodo alcançável domina a si próprio ($n \in D(n)$).
2. **Dominância Estrita ($d \text{ sdom } n$)**: $d$ domina estritamente $n$ se $d \text{ dom } n$ e $d \neq n$.
3. **Dominador Imediato ($\text{idom}(n)$)**: Para $n \neq 1$, é o único dominador estrito $d$ de $n$ que é dominado por todos os demais dominadores estritos de $n$. A relação $\text{idom}$ define uma árvore enraizada em $1$ (a **Árvore de Dominadores**).
4. **Fronteira de Dominância ($\text{DF}(x)$)**: É o conjunto de todos os nodos $y$ tais que $x$ domina **um predecessor** de $y$, mas $x$ **não domina estritamente** $y$:
   $$\text{DF}(x) = \{ y \mid (\exists p \in \text{pred}(y) : x \text{ dom } p) \land \neg(x \text{ sdom } y) \}$$
   Note que um nodo pode pertencer à sua própria fronteira de dominância ($x \in \text{DF}(x)$) quando existe um laço que retorna a $x$.

---

## 2. Complexidade dos Algoritmos Implementados

Sejam $N$ o número de nodos, $E$ o número de arestas e $W = \lceil N / 64 \rceil$ o número de palavras de 64 bits de um `Bitset`:

- **Alcançabilidade (BFS)**: $O(N + E)$.
- **Dominadores $D(n)$**: $O(I \cdot (N + E) \cdot W)$, onde $I$ é o número de iterações até o ponto fixo (em grafos estruturados costuma convergir em poucas passagens; cada interseção executa apenas $W$ operações `AND` bitwise).
- **Dominador Imediato ($\text{idom}$)**: $O(N^2)$ no pior caso na extração por cardinalidade após o cálculo de $D(n)$.
- **Fronteira de Dominância (Cooper, Harvey e Kennedy)**: Percorre apenas nodos de junção ($\ge 2$ predecessores alcançáveis), subindo pela árvore de dominadores de cada predecessor até `idom(b)`. No pior caso teórico é $O(N \cdot E)$, sendo praticamente linear em grafos de programas reais.
- **Memória**: $O(N \cdot W + E)$ bytes.

---

## 3. Validação Experimental com Casos de Teste

Todos os exemplos abaixo estão presentes em `examples/` e foram verificados matematicamente e executados no motor compilado:

### Caso 1: Exemplo da Definição (`examples/grafo.txt`, $N = 4$)
- **Estrutura**: $1 \to 2 \to 3$, laço $3 \to 3$, $3 \to 4$.
- **Dominadores imediatos**: $\text{idom}(2)=1, \text{idom}(3)=2, \text{idom}(4)=3$.
- **Fronteira obtida**:
  - $\text{DF}(1) = \{ \}$
  - $\text{DF}(2) = \{ \}$
  - $\text{DF}(3) = \{ 3 \}$
  - $\text{DF}(4) = \{ \}$

### Caso 2: Estrutura Diamante (`examples/exemplo_diamante.txt`, $N = 4$)
- **Estrutura**: Desvio condicional $1 \to 2$, $1 \to 3$ e convergência $2 \to 4$, $3 \to 4$.
- **Fronteira obtida**:
  - $\text{DF}(1) = \{ \}$, $\text{DF}(2) = \{ 4 \}$, $\text{DF}(3) = \{ 4 \}$, $\text{DF}(4) = \{ \}$

### Caso 3: Grafo com Laço Aninhado de 7 Nodos (`examples/exemplo_slides_7_nodos.txt`)
- **Predecessores**: `2:[1,7]`, `3:[2]`, `4:[2]`, `5:[3]`, `6:[3]`, `7:[5,6]`.
- **Fronteira obtida**:
  - $\text{DF}(1) = \{ \}$
  - $\text{DF}(2) = \{ 2 \}$
  - $\text{DF}(3) = \{ 2 \}$
  - $\text{DF}(4) = \{ \}$
  - $\text{DF}(5) = \{ 7 \}$
  - $\text{DF}(6) = \{ 7 \}$
  - $\text{DF}(7) = \{ 2 \}$

### Caso 4: Grafo de 12 Nodos (`examples/exemplo_slides_12_nodos.txt`)
- **Fronteira obtida**:
  - $\text{DF}(1) = \{ \}$, $\text{DF}(2) = \{ 2 \}$, $\text{DF}(3) = \{ 2 \}$, $\text{DF}(4) = \{ 2 \}$
  - $\text{DF}(5) = \{ 5, 7, 12 \}$, $\text{DF}(6) = \{ 7 \}$, $\text{DF}(7) = \{ 12 \}$
  - $\text{DF}(8) = \{ 5, 8, 12 \}$, $\text{DF}(9) = \{ 5, 8, 12 \}$, $\text{DF}(10) = \{ 5, 12 \}$, $\text{DF}(11) = \{ 12 \}$, $\text{DF}(12) = \{ \}$

### Caso 5: Grafo de 13 Nodos (`examples/exemplo_slides_13_nodos.txt`)
- **Fronteira obtida**:
  - $\text{DF}(1) = \{ \}$, $\text{DF}(2) = \{ 4 \}$, $\text{DF}(3) = \{ 3, 4 \}$, $\text{DF}(4) = \{ 13 \}$
  - $\text{DF}(5) = \{ 4, 5, 12, 13 \}$, $\text{DF}(6) = \{ 4, 8 \}$, $\text{DF}(7) = \{ 8, 12 \}$, $\text{DF}(8) = \{ 5, 13 \}$
  - $\text{DF}(9) = \{ 12 \}$, $\text{DF}(10) = \{ 12 \}$, $\text{DF}(11) = \{ 12 \}$, $\text{DF}(12) = \{ 13 \}$, $\text{DF}(13) = \{ \}$

