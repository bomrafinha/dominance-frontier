/**
 * @file io_formatter.c
 * @brief Implementacao da formatacao de saida em arquivo e exibicao no console.
 */

#include "io_formatter.h"
#include "bitset.h"

#include <stdio.h>

/**
 * @brief Escreve os elementos de um Bitset em formato de conjunto matematico.
 *
 * Gera "{ }" para conjuntos vazios ou "{ v1, v2, ... }" com os identificadores
 * ordenados de forma crescente (1..num_nodos).
 *
 * @param fp Fluxo de destino (arquivo ou stdout).
 * @param bs Bitset a imprimir.
 * @param num_nodos Limite superior dos identificadores de nodos.
 */
static void imprimir_bitset_conjunto(FILE *fp, const Bitset *bs, int num_nodos) {
    bool primeiro = true;
    for (int i = 1; i <= num_nodos; i++) {
        if (bitset_contem(bs, i)) {
            if (primeiro) {
                fprintf(fp, "{ %d", i);
                primeiro = false;
            } else {
                fprintf(fp, ", %d", i);
            }
        }
    }
    if (primeiro) {
        fprintf(fp, "{ }");
    } else {
        fprintf(fp, " }");
    }
}

/**
 * @brief Imprime uma ListaInt no console no formato "{ a, b, ... }".
 *
 * @param lista Lista de inteiros a formatar.
 */
static void imprimir_lista_console(const ListaInt *lista) {
    if (lista->tamanho == 0U) {
        printf("{ }");
        return;
    }
    printf("{ ");
    for (size_t i = 0; i < lista->tamanho; i++) {
        if (i > 0U) {
            printf(", ");
        }
        printf("%d", lista->itens[i]);
    }
    printf(" }");
}

CodigoStatus io_grava_saida_df(
    const char *caminho_arquivo,
    const GrafoFluxo *grafo,
    const AnaliseDominancia *analise) {

    if (caminho_arquivo == NULL || grafo == NULL || analise == NULL) {
        return DF_ERRO_ARGUMENTOS;
    }

    FILE *fp = fopen(caminho_arquivo, "w");
    if (fp == NULL) {
        fprintf(stderr, "[ERRO] Nao foi possivel criar o arquivo de saida: %s\n",
                caminho_arquivo);
        return DF_ERRO_ARQUIVO;
    }

    for (int nodo = 1; nodo <= grafo->num_nodos; nodo++) {
        fprintf(fp, "DF(%d) = ", nodo);
        imprimir_bitset_conjunto(fp, &analise->fronteira[nodo], grafo->num_nodos);
        fprintf(fp, "\n");
    }

    if (ferror(fp)) {
        fprintf(stderr, "[ERRO] Falha durante a gravacao do arquivo: %s\n",
                caminho_arquivo);
        fclose(fp);
        return DF_ERRO_ARQUIVO;
    }

    if (fclose(fp) != 0) {
        fprintf(stderr, "[ERRO] Falha ao fechar o arquivo de saida: %s\n",
                caminho_arquivo);
        return DF_ERRO_ARQUIVO;
    }

    return DF_OK;
}

void io_imprime_analise_console(
    const GrafoFluxo *grafo,
    const AnaliseDominancia *analise) {

    if (grafo == NULL || analise == NULL) {
        return;
    }

    int total_alcancaveis = 0;
    for (int i = 1; i <= grafo->num_nodos; i++) {
        if (analise->alcancavel[i]) {
            total_alcancaveis++;
        }
    }

    printf("\n=== Resumo da Analise de Dominancia ===\n");
    printf("Total de nodos      : %d\n", grafo->num_nodos);
    printf("Nodos alcancaveis   : %d\n", total_alcancaveis);
    printf("Iteracoes (D)       : %zu\n\n", analise->iteracoes_dominadores);

    for (int u = 1; u <= grafo->num_nodos; u++) {
        printf("Nodo %d %s\n",
               u,
               analise->alcancavel[u] ? "[alcancavel]" : "[INALCANCAVEL]");

        printf("  Pred      : ");
        imprimir_lista_console(&grafo->pred[u]);
        printf("\n");

        printf("  D(%d)      : ", u);
        imprimir_bitset_conjunto(stdout, &analise->dominadores[u], grafo->num_nodos);
        printf("\n");

        if (analise->idom[u] > 0) {
            printf("  idom(%d)   : %d\n", u, analise->idom[u]);
        } else {
            printf("  idom(%d)   : -\n", u);
        }

        printf("  DF(%d)     : ", u);
        imprimir_bitset_conjunto(stdout, &analise->fronteira[u], grafo->num_nodos);
        printf("\n");
    }
    printf("\n");
}
