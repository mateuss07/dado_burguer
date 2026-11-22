#ifndef PILHAENC_H
#define PILHAENC_H
#include "produto.h"
#include "listaEnc.h"

typedef struct
{
    Nodo *topo;
} PilhaEnc;

void inicializaPilha(PilhaEnc *p);
int estaVaziaPilha(PilhaEnc *p);
int empilha(PilhaEnc *p, Produto valor);
int desempilha(PilhaEnc *p, Produto *valorRemovido);
int topo(PilhaEnc *p, Produto *valor);
int tamanhoPilha(PilhaEnc *p);
int pilhaConfereReceita(PilhaEnc *p, ListaEnc receita);

#endif
