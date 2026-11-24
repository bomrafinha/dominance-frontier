/**
 * @file dominance.h
 * @brief Motor algoritmico para calculo de alcancabilidade, dominadores,
 *        dominador imediato (idom) e fronteira de dominancia (DF).
 *
 * O pipeline executa quatro fases sequenciais:
 * 1. Busca em largura (BFS) a partir do nodo inicial 1 para identificar nodos alcancaveis.
 * 2. Analise iterativa de fluxo de dados sobre bitsets para obter os conjuntos D(n).
 * 3. Extracao da arvore de dominadores via identificacao do dominador imediato idom(n).
 * 4. Algoritmo de Cooper, Harvey e Kennedy para calcular DF(n) a partir dos pontos de juncao.
 */

#ifndef DF_DOMINANCE_H
#define DF_DOMINANCE_H

#include "common.h"

/**
 * @brief Executa todo o pipeline de analise de dominancia sobre um grafo carregado.
 *
 * Aloca as estruturas internas de AnaliseDominancia e computa alcancabilidade,
 * conjuntos de dominadores, dominadores imediatos e fronteiras de dominancia.
 * Em caso de falha de memoria, libera recursos parciais antes de retornar.
 *
 * @param grafo Grafo de entrada previamente validado e carregado.
 * @param analise Estrutura de saida que armazenara os resultados calculados.
 * @return DF_OK em sucesso ou DF_ERRO_MEMORIA / DF_ERRO_ARGUMENTOS em falha.
 */
CodigoStatus dom_executar_analise(const GrafoFluxo *grafo, AnaliseDominancia *analise);

/**
 * @brief Libera todos os recursos dinamicos alocados em AnaliseDominancia.
 *
 * @param analise Ponteiro para a estrutura de analise a liberar.
 */
void dom_liberar(AnaliseDominancia *analise);

#endif /* DF_DOMINANCE_H */

