#include <stdlib.h>
#include <string.h>
#include "avl.h"
#include "metricas.h"
#include "produto.h"

struct str_NodoAvl {
    Produto dado;
    NodoAvl *esq;
    NodoAvl *dir;
    int altura;
};

int avlAltura(const NodoAvl *no) {
    if (no == NULL) return -1;
    return no->altura;
}

int avlFb(const NodoAvl *no) {
    if (no == NULL) return 0;
    return avlAltura(no->esq) - avlAltura(no->dir);
}

void avlAtualizarAltura(NodoAvl *no) {
    int ae = avlAltura(no->esq);
    int ad = avlAltura(no->dir);

    no->altura = 1 + (ae > ad ? ae : ad);
}

NodoAvl* avlRotDir(NodoAvl *y) {
    NodoAvl *x = y->esq;
    NodoAvl *B = x->dir;

    x->dir = y;
    y->esq = B;

    avlAtualizarAltura(y);
    avlAtualizarAltura(x);

    g_met.avl_rotacoes++;

    return x;
}

NodoAvl* avlRotEsq(NodoAvl *x) {
    NodoAvl *y = x->dir;
    NodoAvl *B = y->esq;

    y->esq = x;
    x->dir = B;

    avlAtualizarAltura(x);
    avlAtualizarAltura(y);

    g_met.avl_rotacoes++;

    return y;
}

NodoAvl* avlReequilibrar(NodoAvl *raiz) {
    if (raiz == NULL) return NULL;

    avlAtualizarAltura(raiz);

    int fb = avlFb(raiz);

    if (fb == 2 && avlFb(raiz->esq) >= 0)
        return avlRotDir(raiz);

    if (fb == -2 && avlFb(raiz->dir) <= 0)
        return avlRotEsq(raiz);

    if (fb == 2 && avlFb(raiz->esq) < 0) {
        raiz->esq = avlRotEsq(raiz->esq);
        return avlRotDir(raiz);
    }

    if (fb == -2 && avlFb(raiz->dir) > 0) {
        raiz->dir = avlRotDir(raiz->dir);
        return avlRotEsq(raiz);
    }

    return raiz;
}

NodoAvl* avlBuscar(NodoAvl *raiz, int cod) {
    if (raiz == NULL) return NULL;

    g_met.avl_comparacoes++;

    if (cod == raiz->dado.codigo)
        return raiz;

    if (cod < raiz->dado.codigo)
        return avlBuscar(raiz->esq, cod);

    return avlBuscar(raiz->dir, cod);
}

NodoAvl* avlInserir(NodoAvl *raiz, Produto valor) {
    if (raiz == NULL) {
        NodoAvl *novo = malloc(sizeof(NodoAvl));

        if (novo == NULL)
            return NULL;

        novo->dado = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        novo->altura = 0;

        g_met.avl_nos++;

        return novo;
    }

    if (valor.codigo < raiz->dado.codigo) {
        raiz->esq = avlInserir(raiz->esq, valor);
    }
    else if (valor.codigo > raiz->dado.codigo) {
        raiz->dir = avlInserir(raiz->dir, valor);
    }
    else {
        return raiz;
    }

    return avlReequilibrar(raiz);
}

NodoAvl* avlMinimo(NodoAvl *raiz) {
    if (raiz == NULL) return NULL;

    while (raiz->esq != NULL)
        raiz = raiz->esq;

    return raiz;
}

NodoAvl* avlMaximo(NodoAvl *raiz) {
    if (raiz == NULL) return NULL;

    while (raiz->dir != NULL)
        raiz = raiz->dir;

    return raiz;
}

NodoAvl* avlRemover(NodoAvl *raiz, int cod) {
    if (raiz == NULL)
        return NULL;

    if (cod < raiz->dado.codigo) {
        raiz->esq = avlRemover(raiz->esq, cod);
    }
    else if (cod > raiz->dado.codigo) {
        raiz->dir = avlRemover(raiz->dir, cod);
    }
    else {
        if (raiz->esq == NULL) {
            NodoAvl *filho = raiz->dir;
            free(raiz);
            return filho;
        }

        if (raiz->dir == NULL) {
            NodoAvl *filho = raiz->esq;
            free(raiz);
            return filho;
        }

        NodoAvl *sucessor = avlMinimo(raiz->dir);

        raiz->dado = sucessor->dado;
        raiz->dir = avlRemover(
            raiz->dir,
            sucessor->dado.codigo
        );
    }

    return avlReequilibrar(raiz);
}

NodoAvl* avlDestruir(NodoAvl *raiz) {
    if (raiz == NULL)
        return NULL;

    avlDestruir(raiz->esq);
    avlDestruir(raiz->dir);

    free(raiz);

    return NULL;
}

NodoAvl* avlInserirPedido(
    NodoAvl *raiz,
    int cod,
    const char *receita
) {
    if (receita == NULL)
        return raiz;

    Produto p;

    p.codigo = cod;

    strncpy(p.nome, receita, sizeof(p.nome) - 1);
    p.nome[sizeof(p.nome) - 1] = '\0';

    p.preco = 0;

    return avlInserir(raiz, p);
}

char* avlBuscarReceita(NodoAvl *raiz, int cod) {
    g_met.avl_buscas++;

    NodoAvl *no = avlBuscar(raiz, cod);

    if (no == NULL)
        return NULL;

    return no->dado.nome;
}

int avlMenorCod(const NodoAvl *raiz) {
    if (raiz == NULL)
        return -1;

    while (raiz->esq != NULL)
        raiz = raiz->esq;

    return raiz->dado.codigo;
}

int avlMaiorCod(const NodoAvl *raiz) {
    if (raiz == NULL)
        return -1;

    while (raiz->dir != NULL)
        raiz = raiz->dir;

    return raiz->dado.codigo;
}