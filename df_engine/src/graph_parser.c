/**
 * @file graph_parser.c
 * @brief Implementacao do parser e construtor do Grafo de Fluxo de Controle.
 *
 * Realiza leitura segura de linhas de tamanho arbitrario, tratamento uniforme
 * de quebras de linha Windows (CRLF) e Unix (LF), filtragem de comentarios e
 * validacao estrita de identificadores de nodos (1..N).
 */

#include "graph_parser.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void lista_int_inicializar(ListaInt *lista) {
    if (lista == NULL) {
        return;
    }
    lista->itens = NULL;
    lista->tamanho = 0U;
    lista->capacidade = 0U;
}

CodigoStatus lista_int_adicionar_unico(ListaInt *lista, int valor) {
    if (lista == NULL) {
        return DF_ERRO_ARGUMENTOS;
    }

    for (size_t i = 0; i < lista->tamanho; i++) {
        if (lista->itens[i] == valor) {
            return DF_OK;
        }
    }

    if (lista->tamanho == lista->capacidade) {
        size_t nova_cap = (lista->capacidade == 0U) ? 4U : (lista->capacidade * 2U);
        int *novo_vet = (int *)realloc(lista->itens, nova_cap * sizeof(int));
        if (novo_vet == NULL) {
            return DF_ERRO_MEMORIA;
        }
        lista->itens = novo_vet;
        lista->capacidade = nova_cap;
    }

    lista->itens[lista->tamanho++] = valor;
    return DF_OK;
}

void lista_int_liberar(ListaInt *lista) {
    if (lista == NULL) {
        return;
    }
    free(lista->itens);
    lista->itens = NULL;
    lista->tamanho = 0U;
    lista->capacidade = 0U;
}

CodigoStatus grafo_inicializar(GrafoFluxo *grafo, int num_nodos) {
    if (grafo == NULL || num_nodos < 1) {
        return DF_ERRO_ARGUMENTOS;
    }

    size_t total_slots = (size_t)num_nodos + 1U;
    ListaInt *pred = (ListaInt *)malloc(total_slots * sizeof(ListaInt));
    ListaInt *succ = (ListaInt *)malloc(total_slots * sizeof(ListaInt));
    if (pred == NULL || succ == NULL) {
        free(pred);
        free(succ);
        grafo->num_nodos = 0;
        grafo->pred = NULL;
        grafo->succ = NULL;
        return DF_ERRO_MEMORIA;
    }

    for (size_t i = 0; i < total_slots; i++) {
        lista_int_inicializar(&pred[i]);
        lista_int_inicializar(&succ[i]);
    }

    grafo->num_nodos = num_nodos;
    grafo->pred = pred;
    grafo->succ = succ;
    return DF_OK;
}

void grafo_liberar(GrafoFluxo *grafo) {
    if (grafo == NULL) {
        return;
    }

    if (grafo->num_nodos > 0) {
        size_t total_slots = (size_t)grafo->num_nodos + 1U;
        if (grafo->pred != NULL) {
            for (size_t i = 0; i < total_slots; i++) {
                lista_int_liberar(&grafo->pred[i]);
            }
        }
        if (grafo->succ != NULL) {
            for (size_t i = 0; i < total_slots; i++) {
                lista_int_liberar(&grafo->succ[i]);
            }
        }
    }

    free(grafo->pred);
    free(grafo->succ);
    grafo->pred = NULL;
    grafo->succ = NULL;
    grafo->num_nodos = 0;
}

/**
 * @brief Le uma linha completa de tamanho arbitrario a partir de fp.
 *
 * Expande o buffer dinamicamente conforme necessario para acomodar listas
 * longas de predecessores sem truncamento silencioso.
 *
 * @param fp Fluxo de leitura aberto em modo texto.
 * @param fim_arquivo Indica se EOF foi atingido sem caracteres lidos.
 * @param erro_mem Indica se ocorreu falha de alocacao no heap.
 * @return Ponteiro recem-alocado para a linha lida (deve ser liberado com free),
 *         ou NULL em EOF/falha.
 */
static char *ler_linha_dinamica(FILE *fp, bool *fim_arquivo, bool *erro_mem) {
    size_t capacidade = 128U;
    size_t tamanho = 0U;
    char *buffer = (char *)malloc(capacidade);
    if (buffer == NULL) {
        *erro_mem = true;
        return NULL;
    }

    *fim_arquivo = false;
    *erro_mem = false;

    while (fgets(buffer + tamanho, (int)(capacidade - tamanho), fp) != NULL) {
        tamanho += strlen(buffer + tamanho);
        if (tamanho > 0U && buffer[tamanho - 1U] == '\n') {
            return buffer;
        }
        if (feof(fp)) {
            return buffer;
        }

        size_t nova_cap = capacidade * 2U;
        char *novo_buf = (char *)realloc(buffer, nova_cap);
        if (novo_buf == NULL) {
            free(buffer);
            *erro_mem = true;
            return NULL;
        }
        buffer = novo_buf;
        capacidade = nova_cap;
    }

    if (tamanho == 0U) {
        free(buffer);
        *fim_arquivo = true;
        return NULL;
    }

    return buffer;
}

/**
 * @brief Remove comentarios inline e espacos nas extremidades da linha.
 *
 * Trunca a string no primeiro marcador de comentario ('#', '//' ou '('),
 * remove '\\r'/'\\n' e retorna ponteiro para o primeiro caractere nao branco.
 *
 * @param linha Buffer mutavel da linha lida.
 * @return Ponteiro para o inicio do conteudo util (string vazia se nao houver tokens).
 */
static char *limpar_linha_entrada(char *linha) {
    for (size_t i = 0; linha[i] != '\0'; i++) {
        if (linha[i] == '#' || linha[i] == '(') {
            linha[i] = '\0';
            break;
        }
        if (linha[i] == '/' && linha[i + 1U] == '/') {
            linha[i] = '\0';
            break;
        }
    }

    char *inicio = linha;
    while (*inicio != '\0' && isspace((unsigned char)*inicio)) {
        inicio++;
    }

    size_t len = strlen(inicio);
    while (len > 0U && isspace((unsigned char)inicio[len - 1U])) {
        inicio[--len] = '\0';
    }

    return inicio;
}

/**
 * @brief Extrai o proximo token separado por espacos, avancando o cursor.
 *
 * @param cursor Ponteiro para a posicao atual na string (atualizado in-place).
 * @return Ponteiro para o token isolado terminado em '\\0', ou NULL se nao houver mais tokens.
 */
static char *proximo_token(char **cursor) {
    char *p = *cursor;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0') {
        *cursor = p;
        return NULL;
    }

    char *tok = p;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        p++;
    }
    if (*p != '\0') {
        *p = '\0';
        p++;
    }
    *cursor = p;
    return tok;
}

/**
 * @brief Converte uma string para inteiro validando formato estrito e limites de int.
 *
 * @param token String contendo o numeral.
 * @param out_val Ponteiro de saida para o inteiro convertido.
 * @return true se a conversao foi exata e dentro de [INT_MIN, INT_MAX]; false caso contrario.
 */
static bool parse_inteiro_estrito(const char *token, int *out_val) {
    if (token == NULL || *token == '\0') {
        return false;
    }

    errno = 0;
    char *fim = NULL;
    long val = strtol(token, &fim, 10);
    if (errno == ERANGE || fim == token || *fim != '\0') {
        return false;
    }
    if (val < (long)INT_MIN || val > (long)INT_MAX) {
        return false;
    }

    *out_val = (int)val;
    return true;
}

/**
 * @brief Le a proxima linha nao vazia (apos remocao de espacos e comentarios).
 *
 * @param fp Fluxo de entrada.
 * @param linha_fisica Contador incremental de numero de linha no arquivo original.
 * @param out_buffer Buffer alocado (liberado pelo chamador), ou NULL em EOF/erro.
 * @param out_limpa Ponteiro dentro de *out_buffer para o texto util.
 * @param fim_arquivo Sinaliza EOF sem novas linhas validas.
 * @return DF_OK em leitura bem-sucedida ou EOF; DF_ERRO_MEMORIA se faltar heap.
 */
static CodigoStatus ler_proxima_linha_util(
    FILE *fp,
    size_t *linha_fisica,
    char **out_buffer,
    char **out_limpa,
    bool *fim_arquivo) {

    *out_buffer = NULL;
    *out_limpa = NULL;
    *fim_arquivo = false;

    while (true) {
        bool eof = false;
        bool err_mem = false;
        char *buf = ler_linha_dinamica(fp, &eof, &err_mem);
        if (err_mem) {
            return DF_ERRO_MEMORIA;
        }
        if (eof || buf == NULL) {
            *fim_arquivo = true;
            return DF_OK;
        }

        (*linha_fisica)++;
        char *limpa = limpar_linha_entrada(buf);
        if (*limpa != '\0') {
            *out_buffer = buf;
            *out_limpa = limpa;
            return DF_OK;
        }

        free(buf);
    }
}

CodigoStatus grafo_carregar_arquivo(const char *caminho_arquivo, GrafoFluxo *grafo) {
    if (caminho_arquivo == NULL || grafo == NULL) {
        return DF_ERRO_ARGUMENTOS;
    }

    grafo->num_nodos = 0;
    grafo->pred = NULL;
    grafo->succ = NULL;

    FILE *fp = fopen(caminho_arquivo, "r");
    if (fp == NULL) {
        fprintf(stderr, "[ERRO] Nao foi possivel abrir o arquivo de entrada: %s\n",
                caminho_arquivo);
        return DF_ERRO_ARQUIVO;
    }

    size_t linha_fisica = 0U;
    char *buffer = NULL;
    char *limpa = NULL;
    bool fim_arquivo = false;

    /* 1. Leitura da primeira linha valida: numero total de nodos N */
    CodigoStatus status = ler_proxima_linha_util(
        fp, &linha_fisica, &buffer, &limpa, &fim_arquivo);
    if (status != DF_OK) {
        fclose(fp);
        return status;
    }
    if (fim_arquivo) {
        fprintf(stderr, "[ERRO] Arquivo de entrada vazio ou sem definicao de nodos: %s\n",
                caminho_arquivo);
        fclose(fp);
        return DF_ERRO_FORMATO;
    }

    char *cursor = limpa;
    char *tok_n = proximo_token(&cursor);
    char *tok_extra = proximo_token(&cursor);
    int num_nodos = 0;
    if (tok_n == NULL || tok_extra != NULL ||
        !parse_inteiro_estrito(tok_n, &num_nodos) || num_nodos < 1) {
        fprintf(stderr,
                "[ERRO] Linha %zu: esperado um unico inteiro positivo para o numero de nodos.\n",
                linha_fisica);
        free(buffer);
        fclose(fp);
        return DF_ERRO_FORMATO;
    }
    free(buffer);
    buffer = NULL;

    status = grafo_inicializar(grafo, num_nodos);
    if (status != DF_OK) {
        fprintf(stderr, "[ERRO] Falha ao alocar estruturas para %d nodos.\n", num_nodos);
        fclose(fp);
        return status;
    }

    /* 2. Leitura das (N - 1) linhas de predecessores, para os nodos 2..N */
    for (int nodo = 2; nodo <= num_nodos; nodo++) {
        status = ler_proxima_linha_util(
            fp, &linha_fisica, &buffer, &limpa, &fim_arquivo);
        if (status != DF_OK) {
            grafo_liberar(grafo);
            fclose(fp);
            return status;
        }
        if (fim_arquivo) {
            fprintf(stderr,
                    "[ERRO] Fim de arquivo inesperado: faltam predecessores para o nodo %d (esperados %d nodos).\n",
                    nodo, num_nodos);
            grafo_liberar(grafo);
            fclose(fp);
            return DF_ERRO_FORMATO;
        }

        cursor = limpa;
        char *tok = proximo_token(&cursor);
        if (tok != NULL && (strcmp(tok, "-") == 0 || strcmp(tok, "0") == 0)) {
            if (proximo_token(&cursor) != NULL) {
                fprintf(stderr,
                        "[ERRO] Linha %zu (nodo %d): marcador de lista vazia ('%s') nao pode vir acompanhado de outros tokens.\n",
                        linha_fisica, nodo, tok);
                free(buffer);
                grafo_liberar(grafo);
                fclose(fp);
                return DF_ERRO_FORMATO;
            }
            free(buffer);
            buffer = NULL;
            continue;
        }

        while (tok != NULL) {
            int pred_id = 0;
            if (!parse_inteiro_estrito(tok, &pred_id) ||
                pred_id < 1 || pred_id > num_nodos) {
                fprintf(stderr,
                        "[ERRO] Linha %zu (nodo %d): predecessor '%s' invalido (deve estar entre 1 e %d).\n",
                        linha_fisica, nodo, tok, num_nodos);
                free(buffer);
                grafo_liberar(grafo);
                fclose(fp);
                return DF_ERRO_FORMATO;
            }

            if (lista_int_adicionar_unico(&grafo->pred[nodo], pred_id) != DF_OK ||
                lista_int_adicionar_unico(&grafo->succ[pred_id], nodo) != DF_OK) {
                free(buffer);
                grafo_liberar(grafo);
                fclose(fp);
                return DF_ERRO_MEMORIA;
            }

            tok = proximo_token(&cursor);
        }

        free(buffer);
        buffer = NULL;
    }

    /* 3. Verifica se nao ha linhas de nodos excedentes alem de N */
    status = ler_proxima_linha_util(
        fp, &linha_fisica, &buffer, &limpa, &fim_arquivo);
    if (status != DF_OK) {
        grafo_liberar(grafo);
        fclose(fp);
        return status;
    }
    if (!fim_arquivo) {
        fprintf(stderr,
                "[ERRO] Linha %zu: conteudo excedente apos os %d nodos declarados.\n",
                linha_fisica, num_nodos);
        free(buffer);
        grafo_liberar(grafo);
        fclose(fp);
        return DF_ERRO_FORMATO;
    }

    fclose(fp);
    return DF_OK;
}

