#include <stdio.h>
#include <stdlib.h>
#include "filaEnc.h"

void inicializaFila(FilaEnc *f) {
    f->frente = NULL;
    f->final = NULL;
}

int estaVaziaFila(FilaEnc *f) {
    return f->frente == NULL;
}

int enfileira(FilaEnc *f, Cliente valor) {
    NodoFila *novo = (NodoFila*) malloc(sizeof(NodoFila));
    if (novo == NULL)
        return 0;

    novo->dado = valor;
    novo->prox = NULL;

    if (f->final != NULL)
        f->final->prox = novo; // o antigo final passa a apontar para o novo nodo
    else
        f->frente = novo;      // fila estava vazia: novo nodo também é a frente

    f->final = novo;
    return 1;
}

int desenfileira(FilaEnc *f, Cliente *valorRemovido) {
    NodoFila *removido;

    if (estaVaziaFila(f)) // underflow
        return 0;

    removido = f->frente;
    *valorRemovido = removido->dado;
    f->frente = removido->prox;

    if (f->frente == NULL) // a fila ficou vazia
        f->final = NULL;

    free(removido);
    return 1;
}

int frente(FilaEnc *f, Cliente *valor) {
    if(estaVaziaFila(f))
        return 0;
    
    *valor = f->frente->dado;
    return 1;
}

int tamanhoFila(FilaEnc *f) {
    NodoFila *aux = f->frente;
    int contador = 0;

    while (aux != NULL) {
        contador++;
        aux = aux->prox;
    }

    return contador;
}


void destruirFila(FilaEnc *f) {
    NodoFila *aux;
    while (f->frente != NULL) {
        aux = f->frente;
        f->frente = aux->prox;
        free(aux);
    }
    f->final = NULL;
}