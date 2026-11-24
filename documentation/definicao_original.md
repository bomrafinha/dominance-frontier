# Definição Original da Atividade (TDE 3)

Transcrição preservada da definição proposta para o TDE 3 da disciplina de Compiladores:

---

```text
Fazer um programa que, a partir da descrição da estrutura do grafo de fluxo de controle, liste os nodos que fazem parte da fronteira de dominância de cada nodo. A descrição do grafo deve ser lida de um arquivo grafo.txt em que a primeira linha contem o número de nodos, e cada linha a seguir contem a lista dos predecessores de cada nodo, a partir do nodo 2. A numeração dos nodos inicia em 1. O nodo 1 é o inicial e não possui nenhum predecessor. Ex:

4    ( o grafo contem 4 nodos)

1  (predecessor do nodo 2)

2 3 (predecessores do nodo 3)

3 (predecessor do nodo 4)

Deve ser gerado um arquivo de saída contendo, para cada nodo, os nodos que compõem sua fronteira de dominância.

A atividade pode ser desenvolvida em duplas.
```

---

## Observações sobre o Exemplo da Definição

No exemplo apresentado no enunciado (`N = 4`):
- Nodo `1`: entrada do grafo (sem predecessores)
- Nodo `2`: predecessor `1`
- Nodo `3`: predecessores `2` e `3` (laço sobre si mesmo)
- Nodo `4`: predecessor `3`

Resultado esperado das fronteiras de dominância:
```text
DF(1) = { }
DF(2) = { }
DF(3) = { 3 }
DF(4) = { }
```

