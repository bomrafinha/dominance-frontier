/**
 * @file bitset.c
 * @brief Implementacao das operacoes sobre conjuntos compactos de bits (Bitset).
 *
 * Toda a aritmetica bitwise e implementada em ISO C11 puro sobre uint64_t,
 * garantindo portabilidade entre compiladores e arquiteturas sem intrinsecos
 * especificos de plataforma.
 */

#include "bitset.h"

#include <stdlib.h>
#include <string.h>

/**
 * @brief Calcula o numero de bits ativos em uma palavra de 64 bits (SWAR).
 *
 * Implementacao paralela em bits (SIMD Within A Register) padrao em C11,
 * executada em tempo constante O(1).
 *
 * @param x Palavra de 64 bits a avaliar.
 * @return Quantidade de bits iguais a 1 em x.
 */
static size_t popcount_u64(uint64_t x) {
    x = x - ((x >> 1) & UINT64_C(0x5555555555555555));
    x = (x & UINT64_C(0x3333333333333333)) +
        ((x >> 2) & UINT64_C(0x3333333333333333));
    x = (x + (x >> 4)) & UINT64_C(0x0F0F0F0F0F0F0F0F);
    return (size_t)((x * UINT64_C(0x0101010101010101)) >> 56);
}

CodigoStatus bitset_criar(Bitset *bs, size_t num_bits) {
    if (bs == NULL || num_bits == 0) {
        return DF_ERRO_ARGUMENTOS;
    }

    size_t num_palavras = (num_bits + 63U) / 64U;
    uint64_t *palavras = (uint64_t *)calloc(num_palavras, sizeof(uint64_t));
    if (palavras == NULL) {
        bs->num_bits = 0;
        bs->num_palavras = 0;
        bs->palavras = NULL;
        return DF_ERRO_MEMORIA;
    }

    bs->num_bits = num_bits;
    bs->num_palavras = num_palavras;
    bs->palavras = palavras;
    return DF_OK;
}

void bitset_liberar(Bitset *bs) {
    if (bs == NULL) {
        return;
    }
    free(bs->palavras);
    bs->palavras = NULL;
    bs->num_bits = 0;
    bs->num_palavras = 0;
}

void bitset_limpar(Bitset *bs) {
    if (bs == NULL || bs->palavras == NULL || bs->num_palavras == 0) {
        return;
    }
    memset(bs->palavras, 0, bs->num_palavras * sizeof(uint64_t));
}

void bitset_adicionar(Bitset *bs, int nodo) {
    if (bs == NULL || bs->palavras == NULL || nodo < 1) {
        return;
    }

    size_t idx = (size_t)(nodo - 1);
    if (idx >= bs->num_bits) {
        return;
    }

    bs->palavras[idx / 64U] |= (UINT64_C(1) << (idx % 64U));
}

void bitset_remover(Bitset *bs, int nodo) {
    if (bs == NULL || bs->palavras == NULL || nodo < 1) {
        return;
    }

    size_t idx = (size_t)(nodo - 1);
    if (idx >= bs->num_bits) {
        return;
    }

    bs->palavras[idx / 64U] &= ~(UINT64_C(1) << (idx % 64U));
}

bool bitset_contem(const Bitset *bs, int nodo) {
    if (bs == NULL || bs->palavras == NULL || nodo < 1) {
        return false;
    }

    size_t idx = (size_t)(nodo - 1);
    if (idx >= bs->num_bits) {
        return false;
    }

    return (bs->palavras[idx / 64U] & (UINT64_C(1) << (idx % 64U))) != 0U;
}

void bitset_copiar(Bitset *dest, const Bitset *orig) {
    if (dest == NULL || orig == NULL || dest->palavras == NULL ||
        orig->palavras == NULL) {
        return;
    }

    size_t palavras = dest->num_palavras < orig->num_palavras
                          ? dest->num_palavras
                          : orig->num_palavras;
    memcpy(dest->palavras, orig->palavras, palavras * sizeof(uint64_t));
}

void bitset_intersecao(Bitset *dest, const Bitset *outro) {
    if (dest == NULL || outro == NULL || dest->palavras == NULL ||
        outro->palavras == NULL) {
        return;
    }

    size_t palavras = dest->num_palavras < outro->num_palavras
                          ? dest->num_palavras
                          : outro->num_palavras;
    for (size_t i = 0; i < palavras; i++) {
        dest->palavras[i] &= outro->palavras[i];
    }
}

void bitset_uniao(Bitset *dest, const Bitset *outro) {
    if (dest == NULL || outro == NULL || dest->palavras == NULL ||
        outro->palavras == NULL) {
        return;
    }

    size_t palavras = dest->num_palavras < outro->num_palavras
                          ? dest->num_palavras
                          : outro->num_palavras;
    for (size_t i = 0; i < palavras; i++) {
        dest->palavras[i] |= outro->palavras[i];
    }
}

bool bitset_igual(const Bitset *a, const Bitset *b) {
    if (a == NULL || b == NULL || a->num_bits != b->num_bits) {
        return false;
    }
    if (a->num_palavras == 0) {
        return true;
    }
    if (a->palavras == NULL || b->palavras == NULL) {
        return a->palavras == b->palavras;
    }

    for (size_t i = 0; i < a->num_palavras; i++) {
        if (a->palavras[i] != b->palavras[i]) {
            return false;
        }
    }
    return true;
}

size_t bitset_contar(const Bitset *bs) {
    if (bs == NULL || bs->palavras == NULL) {
        return 0U;
    }

    size_t total = 0U;
    for (size_t i = 0; i < bs->num_palavras; i++) {
        total += popcount_u64(bs->palavras[i]);
    }
    return total;
}
