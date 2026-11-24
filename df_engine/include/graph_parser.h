/**
 * @file graph_parser.h
 * @brief Leitura, validacao e construcao em memoria do Grafo de Fluxo de Controle.
 *
 * Responsavel por interpretar arquivos de descricao por lista de predecessores,
 * validando limites de identificadores e populando simultaneamente listas de
 * predecessores e sucessores sem duplicidades.
 */

#ifndef DF_GRAPH_PARSER_H
#define DF_GRAPH_PARSER_H

#include "common.h"

/**
 * @brief Inicializa uma ListaInt vazia sem alocacao previa no heap.
 *
 * @param lista Ponteiro para a lista a inicializar.
 */
void lista_int_inicializar(ListaInt *lista);

/**
 * @brief Insere um inteiro na lista somente se ele ainda nao estiver presente.
 *
 * Mantem a ordem de insercao original e expande a capacidade dinamicamente
 * quando necessario.
 *
 * @param lista Ponteiro para a lista alvo.
 * @param valor Valor inteiro a inserir.
 * @return DF_OK em caso de sucesso ou DF_ERRO_MEMORIA se a realocacao falhar.
 */
CodigoStatus lista_int_adicionar_unico(ListaInt *lista, int valor);

/**
 * @brief Libera a memoria alocada por uma ListaInt e restaura estado vazio.
 *
 * @param lista Ponteiro para a lista a liberar.
 */
void lista_int_liberar(ListaInt *lista);

/**
 * @brief Inicializa a estrutura GrafoFluxo para N nodos (1..N).
 *
 * @param grafo Ponteiro para o grafo a inicializar.
 * @param num_nodos Quantidade total de nodos (deve ser >= 1).
 * @return DF_OK, DF_ERRO_ARGUMENTOS ou DF_ERRO_MEMORIA.
 */
CodigoStatus grafo_inicializar(GrafoFluxo *grafo, int num_nodos);

/**
 * @brief Libera integralmente todos os vetores de predecessores e sucessores.
 *
 * @param grafo Ponteiro para o grafo a liberar.
 */
void grafo_liberar(GrafoFluxo *grafo);

/**
 * @brief Carrega a estrutura de um CFG a partir de um arquivo texto no disco.
 *
 * Formato esperado:
 * - Primeira linha valida: inteiro positivo N indicando o numero de nodos.
 * - Proximas (N - 1) linhas validas: listas de predecessores separadas por
 *   espacos para os nodos 2, 3, ..., N em ordem crescente. O nodo 1 e tratado
 *   como entrada e nao possui predecessores.
 * - Linhas em branco e comentarios iniciados por '#', '//' ou '(' sao ignorados.
 * - Os simbolos '0' ou '-' isolados representam lista vazia de predecessores.
 *
 * @param caminho_arquivo Caminho para o arquivo de entrada.
 * @param grafo Ponteiro para a estrutura GrafoFluxo que recebera os dados.
 * @return DF_OK em sucesso ou codigo de erro especifico em falha.
 */
CodigoStatus grafo_carregar_arquivo(const char *caminho_arquivo, GrafoFluxo *grafo);

#endif /* DF_GRAPH_PARSER_H */

