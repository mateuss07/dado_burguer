#include <stdlib.h>
#include "heap.h"

#define HEAP_CAP_INICIAL 16

int heapInicializar(HeapMin *h)
{
    h->v = (int *)malloc(HEAP_CAP_INICIAL * sizeof(int));
    if (h->v == NULL)
        return 0; // falha na alocação
    h->n = 0;
    h->cap = HEAP_CAP_INICIAL;
    return 1;
}

void heapDestruir(HeapMin *h)
{
    free(h->v);
    h->v = NULL;
    h->n = 0;
    h->cap = 0;
}

void heapSubir(HeapMin *h, int i)
{
    while (i > 0)
    {
        int pai = (i - 1) / 2;
        if (h->v[i] >= h->v[pai])
            break; // já está na posição correta
        // troca
        int temp = h->v[i];
        h->v[i] = h->v[pai];
        h->v[pai] = temp;
        i = pai;
    }
}

void heapDescer(HeapMin *h, int i)
{
    while (1)
    {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int menor = i;

        if (esq < h->n && h->v[esq] < h->v[menor])
            menor = esq;
        if (dir < h->n && h->v[dir] < h->v[menor])
            menor = dir;

        if (menor == i)
            break; // já está na posição correta

        // troca
        int temp = h->v[i];
        h->v[i] = h->v[menor];
        h->v[menor] = temp;
        i = menor;
    }
}

int heapInserir(HeapMin *h, int vencimento)
{
    if (h->n >= h->cap)
    {
        int nova_cap = h->cap * 2;
        int *novo_v = (int *)realloc(h->v, nova_cap * sizeof(int));
        if (novo_v == NULL)
            return 0; // falha na realocação
        h->v = novo_v;
        h->cap = nova_cap;
    }
    h->v[h->n] = vencimento;
    heapSubir(h, h->n);
    h->n++;
    return 1;
}

int heapTopo(const HeapMin *h, int *vencimento)
{
    if (h->n == 0)
        return 0; // heap vazio
    *vencimento = h->v[0];
    return 1;
}

int heapRemover(HeapMin *h, int *vencimento)
{
    if (h->n == 0)
        return 0; // heap vazio
    *vencimento = h->v[0];
    h->v[0] = h->v[h->n - 1];
    h->n--;
    heapDescer(h, 0);
    return 1;
}

int heapTamanho(const HeapMin *h)
{
    return h->n;
}

int heapDescartarVencidos(HeapMin *h, int turno)
{
    int descartados = 0;
    while (h->n > 0 && h->v[0] <= turno)
    {
        int temp;
        heapRemover(h, &temp);
        descartados++;
    }
    return descartados;
}