#include "hash.h"
#include <stdlib.h>
#include <string.h>

int hashFuncao(int chave, int m)
{
    const double A = 0.6180339887;
    double x;
    double frac;
    int indice;

    if (m <= 0)
        return -1;

    x = chave * A;
    frac = x - (long)x;

    if (frac < 0.0)
        frac += 1.0;

    indice = (int)(m * frac);

    if (indice < 0) indice = 0;
    if (indice >= m) indice = m - 1;

    return indice;
}

int hashInicializar(TabelaHash *t, int m)
{
    if (t == NULL || m <= 0)
        return 0;

    t->tabela = NULL;
    t->m = 0;
    t->n = 0;
    t->hits = 0;
    t->misses = 0;
    t->colisoes = 0;

    t->tabela = calloc((size_t)m, sizeof(NoHash *));

    if (t->tabela == NULL)
        return 0;

    t->m = m;

    return 1;
}

void hashDestruir(TabelaHash *t)
{
    if (t == NULL)
        return;

    if (t->tabela != NULL) {
        for (int i = 0; i < t->m; i++) {
            NoHash *atual = t->tabela[i];

            while (atual != NULL) {
                NoHash *prox = atual->prox;

                free(atual);

                atual = prox;
            }
        }

        free(t->tabela);
    }

    t->tabela = NULL;
    t->m = 0;
    t->n = 0;
    t->hits = 0;
    t->misses = 0;
    t->colisoes = 0;
}

NoHash *hashBuscar(TabelaHash *t, int codigo)
{
    if (t == NULL || t->tabela == NULL || t->m <= 0) {
        if (t != NULL)
            t->misses++;

        return NULL;
    }

    int i = hashFuncao(codigo, t->m);

    if (i < 0) {
        t->misses++;
        return NULL;
    }

    NoHash *atual = t->tabela[i];

    while (atual != NULL) {
        if (atual->codigo == codigo) {
            t->hits++;
            return atual;
        }

        atual = atual->prox;
    }

    t->misses++;

    return NULL;
}

int hashInserir(TabelaHash *t, int codigo, const char *receita)
{
    if (t == NULL || t->tabela == NULL ||
        t->m <= 0 || receita == NULL)
        return -1;

    int i = hashFuncao(codigo, t->m);

    if (i < 0)
        return -1;

    NoHash *atual = t->tabela[i];

    /* Evita inserir códigos duplicados. */
    while (atual != NULL) {
        if (atual->codigo == codigo)
            return 0;

        atual = atual->prox;
    }

    NoHash *novo = malloc(sizeof(NoHash));

    if (novo == NULL)
        return -1;

    /* Só contabiliza colisão quando já existe outro elemento. */
    if (t->tabela[i] != NULL)
        t->colisoes++;

    novo->codigo = codigo;

    strncpy(
        novo->receita,
        receita,
        HASH_MAX_RECEITA
    );

    novo->receita[HASH_MAX_RECEITA] = '\0';

    novo->prox = t->tabela[i];

    t->tabela[i] = novo;

    t->n++;

    return 1;
}

double hashFatorCarga(const TabelaHash *t)
{
    if (t == NULL || t->m <= 0)
        return 0.0;

    return (double)t->n / (double)t->m;
}

void hashZerarContadores(TabelaHash *t)
{
    if (t == NULL)
        return;

    t->hits = 0;
    t->misses = 0;
    t->colisoes = 0;
}

void hashExportarMetricas(const TabelaHash *t, Metricas *met)
{
    if (t == NULL || met == NULL)
        return;

    met->hash_m = t->m;
    met->hash_n = t->n;
    met->hash_hits = t->hits;
    met->hash_misses = t->misses;
    met->hash_colisoes = t->colisoes;
}