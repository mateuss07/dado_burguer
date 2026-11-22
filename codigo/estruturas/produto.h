#ifndef PRODUTO_H
#define PRODUTO_H

typedef struct
{
    int codigo;
    char nome[100];
    float preco;
} Produto;

typedef struct str_Nodo Nodo;

struct str_Nodo
{
    Nodo *prox;
    Produto dado;
};

#endif