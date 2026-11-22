#include <stdio.h>
#include <stdlib.h>
#include "pilhaEnc.h"
#include "produto.h"
#define MAX_MONTAGEM 20

void inicializaPilha(PilhaEnc *p)
{
    p->topo = NULL;
}

int estaVaziaPilha(PilhaEnc *p)
{
    return p->topo == NULL;
}

int empilha(PilhaEnc *p, Produto valor)
{
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if (novo == NULL)
        return 0;

    novo->dado = valor;
    novo->prox = p->topo; // aponta para o antigo topo
    p->topo = novo;       // o novo nodo passa a ser o topo
    return 1;
}

int desempilha(PilhaEnc *p, Produto *valorRemovido)
{
    Nodo *removido;

    if (estaVaziaPilha(p)) // underflow
        return 0;

    removido = p->topo;
    *valorRemovido = removido->dado;
    p->topo = removido->prox;
    free(removido);
    return 1;
}

int topo(PilhaEnc *p, Produto *valor)
{
    if (estaVaziaPilha(p))
        return 0;

    *valor = p->topo->dado;
    return 1;
}

int tamanhoPilha(PilhaEnc *p)
{
    Nodo *aux = p->topo;
    int contador = 0;

    while (aux != NULL)
    {
        contador++;
        aux = aux->prox;
    }

    return contador;
}
int pilhaConfereReceita(PilhaEnc *p, ListaEnc receita)
{
    char vetorReceita[MAX_MONTAGEM];
    int n = tamanhoPilha(p);
    Nodo *pilhaAtual;
    Nodo *receitaAtual;
    if (n != tamanho(&receita) || n > MAX_MONTAGEM)
    {
        return 0;
    }
    pilhaAtual = p->topo;
    for (int i = n - 1; i >= 0; i--)
    {
        vetorReceita[i] = pilhaAtual->dado.codigo;
        pilhaAtual = pilhaAtual->prox;
    }
    receitaAtual = receita.ini;
    for (int i = 0; i < n; i++)
    {
        if (vetorReceita[i] != receitaAtual->dado.codigo)
        {
            return 0;
        }
        receitaAtual = receitaAtual->prox;
    }
    return 1;
}


void destroiPilha(PilhaEnc *p)
{
    Nodo *aux;
    while (p->topo != NULL)
    {
        aux = p->topo;
        p->topo = aux->prox;
        free(aux);
    }
}


void pilhaParaString(PilhaEnc *p, char *str, int tamanhoMaximo)
{
    Nodo *aux = p->topo;
    int n = tamanhoPilha(p);
    int i;

    if (tamanhoMaximo <= 0)
        return;
    if (n > tamanhoMaximo - 1)
        n = tamanhoMaximo - 1;

    str[n] = '\0';                       // termina a string
    for (i = n - 1; i >= 0 && aux != NULL; i--) {
        str[i] = aux->dado.codigo;       // topo vai para o fim: texto fica de baixo para cima
        aux = aux->prox;
    }
}