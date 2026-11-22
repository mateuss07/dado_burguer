#ifndef AVL_H
#define AVL_H

#include "produto.h"

typedef struct str_NodoAvl NodoAvl;

NodoAvl* avlInserirPedido(NodoAvl *raiz, int cod, const char *receita);
char* avlBuscarReceita(NodoAvl *raiz, int cod);

int avlMenorCod(const NodoAvl *raiz);
int avlMaiorCod(const NodoAvl *raiz);

void avlAtualizarAltura(NodoAvl *no);

int avlAltura(const NodoAvl *no);
int avlFb(const NodoAvl *no);

NodoAvl* avlDestruir(NodoAvl *raiz);
NodoAvl* avlRemover(NodoAvl *raiz, int cod);
NodoAvl* avlBuscar(NodoAvl *raiz, int cod);
NodoAvl* avlReequilibrar(NodoAvl *raiz);

NodoAvl* avlMinimo(NodoAvl *raiz);
NodoAvl* avlMaximo(NodoAvl *raiz);

NodoAvl* avlRotDir(NodoAvl *y);
NodoAvl* avlRotEsq(NodoAvl *x);

#endif