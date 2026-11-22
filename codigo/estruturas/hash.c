/* hash.c - TODO(grupo): TABELA HASH - cache de pedidos (enunciado 4.3)
 * (arquivo vazio de proposito: implemente aqui; declare em hash.h) */
#include "hash.h"
#include <stdlib.h>
#include <string.h>

int hashFuncao(int chave, int m)
{
    const double A = 0.6180339887;
    double x = chave * A;
    double frac = x - (int)x;
    int indice = (int)(m * frac);
    if (indice >= m)
    {
        indice = m - 1;
    }
    return indice;
}
int hashInicializar(TabelaHash *t, int m)
{
    t->m = m;
    t->tabela = (NoHash **)malloc(m * sizeof(NoHash *));
    if (t->tabela == NULL)
    {
        return 0;
    }
    for (int i = 0; i < m; i++)
    {
        t->tabela[i] = NULL;
    }
    t->n = 0;
    t->m = m;
    t->misses = 0;
    t->hits = 0;
    t->colisoes = 0;
    return 1;
}
void hashDestruir(TabelaHash *t)
{
    for (int i = 0; i < t->m; i++)
    {
        NoHash *atual = t->tabela[i];
        while (atual != NULL)
        {
            NoHash *temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }
    free(t->tabela);
    t->tabela = NULL;
}
NoHash *hashBuscar(TabelaHash *t, int codigo)
{
    int i = hashFuncao(codigo, t->m);
    NoHash *atual = t->tabela[i];

    while (atual != NULL)
    {
        if (atual->codigo == codigo)
        {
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
    int i = hashFuncao(codigo, t->m);
    NoHash *novo = (NoHash *)malloc(sizeof(NoHash));
    NoHash *atual = t->tabela[i];
    if (t->tabela == NULL)
    {
        return -1;
    }
    if (t->tabela[i] != NULL)
    {
        t->colisoes++;
    }
    while (atual != NULL)
    {
        if (atual->codigo == codigo)
        {
            free(novo);
            return 0;
        }
        atual = atual->prox;
    }
    if (novo == NULL)
    {
        return -1;
    }
    novo->codigo = codigo;
    strncpy(novo->receita, receita, HASH_MAX_RECEITA);
    novo->receita[HASH_MAX_RECEITA] = '\0';
    novo->prox = t->tabela[i];
    t->tabela[i] = novo;
    t->n++;
    return 1;
}
double hashFatorCarga(const TabelaHash *t)
{
    if (t->m == 0)
    {
        return 0.0;
    }
    return (double)t->n / t->m;
}
void hashZerarContadores(TabelaHash *t)
{
    t->hits = 0;
    t->misses = 0;
    t->colisoes = 0;
}

void hashExportarMetricas(const TabelaHash *t, Metricas *met)
{
    met->hash_m = t->m;
    met->hash_n = t->n;
    met->hash_hits = t->hits;
    met->hash_misses = t->misses;
    met->hash_colisoes = t->colisoes;
}
