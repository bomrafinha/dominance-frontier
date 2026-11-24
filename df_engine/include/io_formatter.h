/**
 * @file io_formatter.h
 * @brief Formatacao e persistencia dos resultados da analise de dominancia.
 *
 * Separa a emissao do arquivo de saida estruturado (focado na fronteira de
 * dominancia de cada nodo) da exibicao detalhada de diagnostico no terminal.
 */

#ifndef DF_IO_FORMATTER_H
#define DF_IO_FORMATTER_H

#include "common.h"

/**
 * @brief Grava no arquivo de saida a fronteira de dominancia de cada nodo.
 *
 * Para cada nodo n de 1 ate N em ordem crescente, escreve uma linha no formato:
 * - DF(n) = { }                  quando a fronteira for vazia;
 * - DF(n) = { v1, v2, ..., vk }  quando houver elementos (ordenados).
 *
 * @param caminho_arquivo Caminho do arquivo de saida a criar ou sobrescrever.
 * @param grafo Grafo analisado.
 * @param analise Resultado da analise de dominancia.
 * @return DF_OK em sucesso ou DF_ERRO_ARQUIVO / DF_ERRO_ARGUMENTOS em falha.
 */
CodigoStatus io_grava_saida_df(
    const char *caminho_arquivo,
    const GrafoFluxo *grafo,
    const AnaliseDominancia *analise);

/**
 * @brief Imprime no console o resumo completo do grafo e da analise de dominancia.
 *
 * Exibe quantidade de nodos, nodos alcancaveis, iteracoes ate ponto fixo,
 * tabela com predecessores, dominadores D(n), dominador imediato idom(n)
 * e fronteira de dominancia DF(n) para cada nodo.
 *
 * @param grafo Grafo analisado.
 * @param analise Resultado da analise de dominancia.
 */
void io_imprime_analise_console(
    const GrafoFluxo *grafo,
    const AnaliseDominancia *analise);

#endif /* DF_IO_FORMATTER_H */

