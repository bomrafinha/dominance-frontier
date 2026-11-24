/**
 * @file dominance.c
 * @brief Implementacao dos algoritmos de alcancabilidade, dominadores,
 *        arvore de dominadores (idom) e fronteira de dominancia (DF).
 *
 * Adota o algoritmo iterativo de fluxo de dados sobre bitsets para calcular
 * D(n), seguido pela extracao da relacao de dominador imediato idom(n) e
 * pelo algoritmo de Cooper, Harvey e Kennedy para calcular DF(n) diretamente
 * a partir dos nodos de juncao do grafo.
 */

#include "dominance.h"
#include "bitset.h"

#include <stdlib.h>

/**
 * @brief Marca todos os nodos alcancaveis a partir do nodo inicial 1 via BFS.
 *
 * Isolar nodos inalcançaveis garante que componentes desconectados nao
 * contaminem as intersecoes de dominadores nem criem ciclos ao percorrer idom.
 *
 * @param grafo Grafo de entrada.
 * @param alcancavel Vetor booleano de tamanho (num_nodos + 1).
 * @return DF_OK em sucesso ou DF_ERRO_MEMORIA se faltar heap para a fila.
 */
static CodigoStatus dom_calcular_alcancaveis(const GrafoFluxo *grafo, bool *alcancavel) {
    int n = grafo->num_nodos;
    int *fila = (int *)malloc((size_t)(n + 1) * sizeof(int));
    if (fila == NULL) {
        return DF_ERRO_MEMORIA;
    }

    for (int i = 0; i <= n; i++) {
        alcancavel[i] = false;
    }

    size_t frente = 0U;
    size_t tras = 0U;

    alcancavel[1] = true;
    fila[tras++] = 1;

    while (frente < tras) {
        int u = fila[frente++];
        const ListaInt *succ = &grafo->succ[u];
        for (size_t i = 0; i < succ->tamanho; i++) {
            int v = succ->itens[i];
            if (v >= 1 && v <= n && !alcancavel[v]) {
                alcancavel[v] = true;
                fila[tras++] = v;
            }
        }
    }

    free(fila);
    return DF_OK;
}

/**
 * @brief Calcula os conjuntos de dominadores D(n) via equacao iterativa de ponto fixo.
 *
 * Equacoes aplicadas:
 * - D(1) = {1}
 * - Para todo nodo alcancavel n >= 2:
 *   D(n) = {n} U intersecao_{p in pred(n), p alcancavel} D(p)
 *
 * Inicialmente, D(n) recebe o conjunto de todos os nodos alcancaveis e e
 * refinado iterativamente ate nenhuma alteracao ocorrer em qualquer nodo.
 *
 * @param grafo Grafo de fluxo de controle.
 * @param analise Estrutura onde dominadores[] e iteracoes_dominadores serao gravados.
 * @return DF_OK ou DF_ERRO_MEMORIA.
 */
static CodigoStatus dom_calcular_dominadores(
    const GrafoFluxo *grafo,
    AnaliseDominancia *analise) {

    int n = grafo->num_nodos;
    Bitset todos_alcancaveis;
    Bitset intersec;
    Bitset novo_dom;

    if (bitset_criar(&todos_alcancaveis, (size_t)n) != DF_OK) {
        return DF_ERRO_MEMORIA;
    }
    if (bitset_criar(&intersec, (size_t)n) != DF_OK) {
        bitset_liberar(&todos_alcancaveis);
        return DF_ERRO_MEMORIA;
    }
    if (bitset_criar(&novo_dom, (size_t)n) != DF_OK) {
        bitset_liberar(&todos_alcancaveis);
        bitset_liberar(&intersec);
        return DF_ERRO_MEMORIA;
    }

    for (int i = 1; i <= n; i++) {
        if (analise->alcancavel[i]) {
            bitset_adicionar(&todos_alcancaveis, i);
        }
    }

    /* Passo base: D(1) = {1}; nodos alcancaveis iniciam com todos os alcancaveis */
    bitset_limpar(&analise->dominadores[1]);
    bitset_adicionar(&analise->dominadores[1], 1);

    for (int i = 2; i <= n; i++) {
        if (analise->alcancavel[i]) {
            bitset_copiar(&analise->dominadores[i], &todos_alcancaveis);
        } else {
            bitset_limpar(&analise->dominadores[i]);
        }
    }

    /* Refinamento iterativo ate atingir ponto fixo */
    analise->iteracoes_dominadores = 0U;
    bool mudou;
    do {
        mudou = false;
        analise->iteracoes_dominadores++;

        for (int u = 2; u <= n; u++) {
            if (!analise->alcancavel[u]) {
                continue;
            }

            const ListaInt *preds = &grafo->pred[u];
            bool tem_pred_alcancavel = false;

            for (size_t k = 0; k < preds->tamanho; k++) {
                int p = preds->itens[k];
                if (!analise->alcancavel[p]) {
                    continue;
                }
                if (!tem_pred_alcancavel) {
                    bitset_copiar(&intersec, &analise->dominadores[p]);
                    tem_pred_alcancavel = true;
                } else {
                    bitset_intersecao(&intersec, &analise->dominadores[p]);
                }
            }

            if (tem_pred_alcancavel) {
                bitset_copiar(&novo_dom, &intersec);
            } else {
                bitset_limpar(&novo_dom);
            }
            bitset_adicionar(&novo_dom, u);

            if (!bitset_igual(&novo_dom, &analise->dominadores[u])) {
                bitset_copiar(&analise->dominadores[u], &novo_dom);
                mudou = true;
            }
        }
    } while (mudou);

    bitset_liberar(&todos_alcancaveis);
    bitset_liberar(&intersec);
    bitset_liberar(&novo_dom);
    return DF_OK;
}

/**
 * @brief Determina o dominador imediato idom(n) para cada nodo alcancavel.
 *
 * Como os dominadores de qualquer nodo alcancavel n formam uma cadeia totalmente
 * ordenada pela relacao de dominancia, seu dominador imediato e exatamente o
 * unico dominador estrito d em D(n) - {n} cuja cardinalidade |D(d)| e igual
 * a |D(n)| - 1.
 *
 * @param grafo Grafo analisado.
 * @param analise Estrutura contendo dominadores[] preenchidos e onde idom[] sera gravado.
 * @return DF_OK ou DF_ERRO_MEMORIA.
 */
static CodigoStatus dom_calcular_idom(
    const GrafoFluxo *grafo,
    AnaliseDominancia *analise) {

    int n = grafo->num_nodos;
    size_t *cardinalidades = (size_t *)calloc((size_t)(n + 1), sizeof(size_t));
    if (cardinalidades == NULL) {
        return DF_ERRO_MEMORIA;
    }

    for (int i = 1; i <= n; i++) {
        if (analise->alcancavel[i]) {
            cardinalidades[i] = bitset_contar(&analise->dominadores[i]);
        }
        analise->idom[i] = 0;
    }

    for (int u = 2; u <= n; u++) {
        if (!analise->alcancavel[u] || cardinalidades[u] < 2U) {
            continue;
        }

        size_t alvo = cardinalidades[u] - 1U;
        for (int d = 1; d <= n; d++) {
            if (d != u &&
                analise->alcancavel[d] &&
                bitset_contem(&analise->dominadores[u], d) &&
                cardinalidades[d] == alvo) {
                analise->idom[u] = d;
                break;
            }
        }
    }

    free(cardinalidades);
    return DF_OK;
}

/**
 * @brief Calcula a fronteira de dominancia DF(n) para todos os nodos do grafo.
 *
 * Implementa o algoritmo de Cooper, Harvey e Kennedy:
 * Para cada nodo de juncao b (nodo alcancavel com >= 2 predecessores alcancaveis),
 * percorre a cadeia de dominadores imediatos a partir de cada predecessor p de b,
 * parando estritamente antes de idom(b). Todos os nodos visitados (runner)
 * dominam p mas nao dominam estritamente b; logo, b pertence a DF(runner).
 *
 * @param grafo Grafo analisado.
 * @param analise Estrutura com idom[] calculado e onde fronteira[] sera populado.
 */
static void dom_calcular_fronteira(
    const GrafoFluxo *grafo,
    AnaliseDominancia *analise) {

    int n = grafo->num_nodos;
    for (int i = 1; i <= n; i++) {
        bitset_limpar(&analise->fronteira[i]);
    }

    for (int b = 2; b <= n; b++) {
        if (!analise->alcancavel[b]) {
            continue;
        }

        const ListaInt *preds = &grafo->pred[b];
        size_t preds_alcancaveis = 0U;
        for (size_t k = 0; k < preds->tamanho; k++) {
            int p = preds->itens[k];
            if (p >= 1 && p <= n && analise->alcancavel[p]) {
                preds_alcancaveis++;
            }
        }

        if (preds_alcancaveis < 2U) {
            continue;
        }

        int limite = analise->idom[b];
        for (size_t k = 0; k < preds->tamanho; k++) {
            int p = preds->itens[k];
            if (p < 1 || p > n || !analise->alcancavel[p]) {
                continue;
            }

            int runner = p;
            while (runner != 0 && runner != limite) {
                bitset_adicionar(&analise->fronteira[runner], b);
                runner = analise->idom[runner];
            }
        }
    }
}

CodigoStatus dom_executar_analise(const GrafoFluxo *grafo, AnaliseDominancia *analise) {
    if (grafo == NULL || analise == NULL || grafo->num_nodos < 1) {
        return DF_ERRO_ARGUMENTOS;
    }

    int n = grafo->num_nodos;
    size_t slots = (size_t)n + 1U;

    analise->num_nodos = n;
    analise->iteracoes_dominadores = 0U;
    analise->alcancavel = (bool *)calloc(slots, sizeof(bool));
    analise->idom = (int *)calloc(slots, sizeof(int));
    analise->dominadores = (Bitset *)calloc(slots, sizeof(Bitset));
    analise->fronteira = (Bitset *)calloc(slots, sizeof(Bitset));

    if (analise->alcancavel == NULL || analise->idom == NULL ||
        analise->dominadores == NULL || analise->fronteira == NULL) {
        dom_liberar(analise);
        return DF_ERRO_MEMORIA;
    }

    for (int i = 1; i <= n; i++) {
        if (bitset_criar(&analise->dominadores[i], (size_t)n) != DF_OK ||
            bitset_criar(&analise->fronteira[i], (size_t)n) != DF_OK) {
            dom_liberar(analise);
            return DF_ERRO_MEMORIA;
        }
    }

    CodigoStatus status = dom_calcular_alcancaveis(grafo, analise->alcancavel);
    if (status != DF_OK) {
        dom_liberar(analise);
        return status;
    }

    status = dom_calcular_dominadores(grafo, analise);
    if (status != DF_OK) {
        dom_liberar(analise);
        return status;
    }

    status = dom_calcular_idom(grafo, analise);
    if (status != DF_OK) {
        dom_liberar(analise);
        return status;
    }

    dom_calcular_fronteira(grafo, analise);
    return DF_OK;
}

void dom_liberar(AnaliseDominancia *analise) {
    if (analise == NULL) {
        return;
    }

    if (analise->num_nodos > 0) {
        for (int i = 1; i <= analise->num_nodos; i++) {
            if (analise->dominadores != NULL) {
                bitset_liberar(&analise->dominadores[i]);
            }
            if (analise->fronteira != NULL) {
                bitset_liberar(&analise->fronteira[i]);
            }
        }
    }

    free(analise->alcancavel);
    free(analise->idom);
    free(analise->dominadores);
    free(analise->fronteira);

    analise->alcancavel = NULL;
    analise->idom = NULL;
    analise->dominadores = NULL;
    analise->fronteira = NULL;
    analise->num_nodos = 0;
    analise->iteracoes_dominadores = 0U;
}

