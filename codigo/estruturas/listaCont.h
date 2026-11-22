#ifndef LISTA_CONT_H
#define LISTA_CONT_H

#include <stddef.h>
#include "arquivos.h"

typedef struct {
    EntradaHistorico *dados;
    size_t n;
    size_t cap;
} ListaContDin;

ListaContDin *listaCont_criar(void);

void listaCont_destruir(ListaContDin *l);

int listaCont_anexar(
    ListaContDin *l,
    const EntradaHistorico *e
);

size_t listaCont_tamanho(const ListaContDin *l);

const EntradaHistorico *listaCont_obter(
    const ListaContDin *l,
    size_t i
);

ListaContDin *listaCont_copiar(const ListaContDin *l);

#endif