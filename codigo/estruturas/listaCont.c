#include <stdlib.h>
#include <string.h>
#include "listaCont.h"

#define CAP_INICIAL 16

ListaContDin *listaCont_criar(void)
{
    ListaContDin *l = malloc(sizeof *l);
    if (!l) return NULL;
    l->dados = malloc(CAP_INICIAL * sizeof *l->dados);
    if (!l->dados) { free(l); return NULL; }
    l->n = 0;
    l->cap = CAP_INICIAL;
    return l;
}

void listaCont_destruir(ListaContDin *l)
{
    if (!l) return;
    free(l->dados);
    free(l);
}

int listaCont_anexar(ListaContDin *l, const EntradaHistorico *e)
{
    if (!l || !e) return 0;
    if (l->n == l->cap) {
        size_t nova = l->cap * 2;
        EntradaHistorico *p = realloc(l->dados, nova * sizeof *p);
        if (!p) return 0;
        l->dados = p;
        l->cap = nova;
    }
    l->dados[l->n++] = *e;
    return 1;
}

size_t listaCont_tamanho(const ListaContDin *l)
{
    return l ? l->n : 0;
}

const EntradaHistorico *listaCont_obter(const ListaContDin *l, size_t i)
{
    if (!l || i >= l->n) return NULL;
    return &l->dados[i];
}
ListaContDin *listaCont_copiar(const ListaContDin *l)
{
    ListaContDin *c = listaCont_criar();
    if (!c) return NULL;
    for (size_t i = 0; i < listaCont_tamanho(l); i++) {
        if (!listaCont_anexar(c, listaCont_obter(l, i))) {
            listaCont_destruir(c);
            return NULL;
        }
    }
    return c;
}