#ifndef FILAENC_H
#define FILAENC_H

#include "pilhaEnc.h"

#define CLIENTE_TAM_RECEITA 16

typedef struct {
    int  codigo;
    char receita[CLIENTE_TAM_RECEITA];
} Cliente;
 
typedef struct str_NodoFila NodoFila;
 
struct str_NodoFila {
    NodoFila *prox;
    Cliente   dado;
};


typedef struct {
    NodoFila *frente;
    NodoFila *final;
} FilaEnc;

void inicializaFila(FilaEnc *f);
int  estaVaziaFila(FilaEnc *f);
int  enfileira(FilaEnc *f, Cliente valor);
int  desenfileira(FilaEnc *f, Cliente *valorRemovido);
int  frente(FilaEnc *f, Cliente *valor);
int  tamanhoFila(FilaEnc *f);
void destruirFila(FilaEnc *f);

#endif
