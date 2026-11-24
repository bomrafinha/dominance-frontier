/**
 * @file common.h
 * @brief Definicoes fundamentais, codigos de estado e estruturas de dados
 *        compartilhadas pelo motor de calculo de fronteiras de dominancia.
 *
 * Todas as representacoes de nodos utilizam indexacao 1-based (de 1 ate N),
 * em conformidade com a representacao canonica de grafos de fluxo de controle
 * onde o nodo 1 e o ponto de entrada unico do grafo.
 */

#ifndef DF_COMMON_H
#define DF_COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Codigos de retorno padronizados para operacoes do motor.
 */
typedef enum {
    DF_OK = 0,              /**< Operacao concluida com sucesso. */
    DF_ERRO_ARGUMENTOS = 1, /**< Argumentos de linha de comando invalidos. */
    DF_ERRO_ARQUIVO = 2,    /**< Falha ao abrir, ler ou gravar arquivo em disco. */
    DF_ERRO_FORMATO = 3,    /**< Erro de sintaxe ou inconsistencia estrutural no grafo. */
    DF_ERRO_MEMORIA = 4     /**< Falha ao alocar memoria dinamica no heap. */
} CodigoStatus;

/**
 * @brief Conjunto compacto de nodos representado por vetor dinamico de bits.
 *
 * Suporta grafos de tamanho arbitrario alocando palavras de 64 bits
 * proporcionalmente a quantidade de nodos. O bit de indice (nodo - 1) indica
 * a pertinencia do nodo ao conjunto.
 */
typedef struct {
    size_t num_bits;     /**< Capacidade logica em bits (tipicamente N). */
    size_t num_palavras; /**< Quantidade de blocos uint64_t alocados. */
    uint64_t *palavras;  /**< Vetor contiguo de palavras de 64 bits. */
} Bitset;

/**
 * @brief Lista dinamica de identificadores inteiros (1-based) de nodos.
 */
typedef struct {
    int *itens;        /**< Vetor dinamico de inteiros. */
    size_t tamanho;    /**< Quantidade atual de elementos armazenados. */
    size_t capacidade; /**< Capacidade alocada no vetor itens. */
} ListaInt;

/**
 * @brief Representacao explicita de um Grafo de Fluxo de Controle (CFG).
 *
 * Os vetores pred e succ possuem tamanho (num_nodos + 1), permitindo acesso
 * direto pelo indice do nodo no intervalo fechado [1, num_nodos].
 * O indice 0 nao e utilizado para nodos.
 */
typedef struct {
    int num_nodos;  /**< Numero total de nodos do grafo (N >= 1). */
    ListaInt *pred; /**< pred[u] armazena a lista de predecessores do nodo u. */
    ListaInt *succ; /**< succ[u] armazena a lista de sucessores do nodo u. */
} GrafoFluxo;

/**
 * @brief Resultado completo da analise de dominancia sobre um GrafoFluxo.
 *
 * Consolida alcancabilidade a partir do nodo inicial, conjuntos de dominadores,
 * dominadores imediatos e fronteiras de dominancia para cada nodo em [1, N].
 */
typedef struct {
    int num_nodos;                /**< Numero de nodos cobertos pela analise. */
    bool *alcancavel;             /**< alcancavel[u] indica se u e atingivel a partir do nodo 1. */
    Bitset *dominadores;          /**< dominadores[u] representa D(u). */
    int *idom;                    /**< idom[u] armazena o dominador imediato de u (0 se inexistente). */
    Bitset *fronteira;            /**< fronteira[u] representa DF(u), a fronteira de dominancia de u. */
    size_t iteracoes_dominadores; /**< Total de iteracoes ate a convergencia de D(u). */
} AnaliseDominancia;

#endif /* DF_COMMON_H */

