/**
 * @file main.c
 * @brief Ponto de entrada do motor de calculo de Fronteiras de Dominancia.
 *
 * Orquestra a leitura dos parametros de linha de comando, o carregamento do
 * grafo de fluxo de controle, a execucao da analise de dominancia e a gravacao
 * do arquivo de saida com as fronteiras de dominancia de cada nodo.
 */

#include "common.h"
#include "dominance.h"
#include "graph_parser.h"
#include "io_formatter.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/**
 * @brief Verifica se um caminho de arquivo existe e pode ser aberto para leitura.
 *
 * @param caminho Caminho do arquivo a testar.
 * @return true se o arquivo existir e puder ser aberto; false caso contrario.
 */
static bool arquivo_existe(const char *caminho) {
    FILE *fp = fopen(caminho, "r");
    if (fp == NULL) {
        return false;
    }
    fclose(fp);
    return true;
}

/**
 * @brief Imprime instrucoes de uso pela linha de comando.
 *
 * @param nome_programa Nome do executavel recebido via argv[0].
 */
static void exibir_ajuda(const char *nome_programa) {
    printf("Uso: %s [arquivo_entrada] [arquivo_saida]\n\n", nome_programa);
    printf("Calcula a Fronteira de Dominancia (DF) de cada nodo de um Grafo de Fluxo de Controle.\n\n");
    printf("Argumentos opcionais:\n");
    printf("  arquivo_entrada  Caminho do arquivo de grafo (padrao: grafo.txt ou examples/grafo.txt)\n");
    printf("  arquivo_saida    Caminho do arquivo de saida (padrao: saida_df.txt)\n");
    printf("  -h, --help       Exibe esta mensagem de ajuda\n");
}

int main(int argc, char *argv[]) {
    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        exibir_ajuda(argv[0]);
        return DF_OK;
    }

    const char *arquivo_entrada = NULL;
    const char *arquivo_saida = "saida_df.txt";

    if (argc >= 2) {
        arquivo_entrada = argv[1];
    } else if (arquivo_existe("grafo.txt")) {
        arquivo_entrada = "grafo.txt";
    } else if (arquivo_existe("examples/grafo.txt")) {
        arquivo_entrada = "examples/grafo.txt";
    } else {
        arquivo_entrada = "grafo.txt";
    }

    if (argc >= 3) {
        arquivo_saida = argv[2];
    }

    printf("=============================================================\n");
    printf("  Dominance Frontier Engine - Analise de Grafos de Fluxo\n");
    printf("=============================================================\n");
    printf("Entrada : %s\n", arquivo_entrada);
    printf("Saida   : %s\n", arquivo_saida);

    GrafoFluxo grafo;
    CodigoStatus status = grafo_carregar_arquivo(arquivo_entrada, &grafo);
    if (status != DF_OK) {
        return (int)status;
    }

    AnaliseDominancia analise;
    status = dom_executar_analise(&grafo, &analise);
    if (status != DF_OK) {
        fprintf(stderr, "[ERRO] Falha ao executar analise de dominancia (codigo %d).\n",
                (int)status);
        grafo_liberar(&grafo);
        return (int)status;
    }

    io_imprime_analise_console(&grafo, &analise);

    status = io_grava_saida_df(arquivo_saida, &grafo, &analise);
    if (status != DF_OK) {
        dom_liberar(&analise);
        grafo_liberar(&grafo);
        return (int)status;
    }

    printf("Arquivo de fronteiras de dominancia gravado em: %s\n", arquivo_saida);

    dom_liberar(&analise);
    grafo_liberar(&grafo);
    return DF_OK;
}

