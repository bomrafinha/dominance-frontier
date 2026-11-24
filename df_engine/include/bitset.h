/**
 * @file bitset.h
 * @brief Interface para manipulacao de conjuntos de nodos baseados em vetores de bits.
 *
 * Fornece operacoes de conjunto em tempo proporcional a (N / 64), utilizando
 * exclusivamente operacoes bitwise padrao ISO C11 sem dependencia de extensoes
 * especificas de compilador.
 */

#ifndef DF_BITSET_H
#define DF_BITSET_H

#include "common.h"

/**
 * @brief Inicializa e aloca um Bitset zerado com capacidade para num_bits nodos.
 *
 * @param bs Ponteiro para a estrutura Bitset a inicializar.
 * @param num_bits Quantidade maxima de elementos representaveis (bits).
 * @return DF_OK em caso de sucesso ou DF_ERRO_MEMORIA / DF_ERRO_ARGUMENTOS em falha.
 */
CodigoStatus bitset_criar(Bitset *bs, size_t num_bits);

/**
 * @brief Libera a memoria interna associada a um Bitset e zera seus campos.
 *
 * Operacao idempotente: segura mesmo quando chamada em estruturas ja zeradas.
 *
 * @param bs Ponteiro para o Bitset a liberar.
 */
void bitset_liberar(Bitset *bs);

/**
 * @brief Remove todos os elementos do conjunto (zera todos os bits).
 *
 * @param bs Ponteiro para o Bitset alvo.
 */
void bitset_limpar(Bitset *bs);

/**
 * @brief Insere o nodo (1-based) no conjunto.
 *
 * Valores fora do intervalo [1, num_bits] sao ignorados com seguranca.
 *
 * @param bs Ponteiro para o Bitset alvo.
 * @param nodo Identificador 1-based do nodo a inserir.
 */
void bitset_adicionar(Bitset *bs, int nodo);

/**
 * @brief Remove o nodo (1-based) do conjunto, se presente.
 *
 * @param bs Ponteiro para o Bitset alvo.
 * @param nodo Identificador 1-based do nodo a remover.
 */
void bitset_remover(Bitset *bs, int nodo);

/**
 * @brief Verifica se o nodo (1-based) pertence ao conjunto.
 *
 * @param bs Ponteiro para o Bitset consultado.
 * @param nodo Identificador 1-based do nodo pesquisado.
 * @return true se o bit correspondente estiver ativo; false caso contrario.
 */
bool bitset_contem(const Bitset *bs, int nodo);

/**
 * @brief Copia integralmente o conteudo de orig para dest.
 *
 * Ambos os Bitsets devem possuir a mesma capacidade logica (num_bits).
 *
 * @param dest Bitset de destino.
 * @param orig Bitset de origem.
 */
void bitset_copiar(Bitset *dest, const Bitset *orig);

/**
 * @brief Atualiza dest com a intersecao de conjuntos: dest = dest AND outro.
 *
 * @param dest Bitset acumulador de destino.
 * @param outro Bitset operando da intersecao.
 */
void bitset_intersecao(Bitset *dest, const Bitset *outro);

/**
 * @brief Atualiza dest com a uniao de conjuntos: dest = dest OR outro.
 *
 * @param dest Bitset acumulador de destino.
 * @param outro Bitset operando da uniao.
 */
void bitset_uniao(Bitset *dest, const Bitset *outro);

/**
 * @brief Compara dois conjuntos quanto a igualdade exata de membros.
 *
 * @param a Primeiro conjunto.
 * @param b Segundo conjunto.
 * @return true se possuirem mesma capacidade e mesmos elementos; false caso contrario.
 */
bool bitset_igual(const Bitset *a, const Bitset *b);

/**
 * @brief Conta o numero de elementos ativos (cardinalidade) no conjunto.
 *
 * @param bs Ponteiro para o Bitset analisado.
 * @return Quantidade de bits definidos como 1.
 */
size_t bitset_contar(const Bitset *bs);

#endif /* DF_BITSET_H */

