#include <stdio.h>
#include <stdlib.h>
#include "listaEnc.h"
#include "produto.h"

void inicializar(ListaEnc *lista)
{
    lista->ini = NULL;
}

int tamanho(const ListaEnc *lista)
{
    Nodo *aux = lista->ini;
    int contador = 0;

    while (aux != NULL)
    {
        contador++;
        aux = aux->prox;
    }

    return contador;
}

void imprimir(const ListaEnc *lista)
{
    Nodo *aux;
    aux = lista->ini;

    while (aux != NULL)
    {
        printf("Codigo: %d\n", aux->dado.codigo);
        printf("Nome: %s\n", aux->dado.nome);
        printf("Preco: %.2f\n", aux->dado.preco);
        printf("-------\n");
        aux = aux->prox;
    }
}

Produto buscar(const ListaEnc *lista, int codigo)
{
    Nodo *aux;
    Produto prod = {0, "", 0.0f};
    aux = lista->ini;

    while (aux != NULL)
    {
        if (aux->dado.codigo == codigo)
            return aux->dado;
        aux = aux->prox;
    }

    return prod; // não encontrado: produto "vazio"
}

int inserirInicio(ListaEnc *lista, Produto prod)
{
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if (novo == NULL)
        return 0; // falha na alocação

    novo->dado = prod;
    novo->prox = lista->ini; // o novo nodo aponta para o antigo início
    lista->ini = novo;       // o novo nodo passa a ser o início

    return 1;
}

int inserirFim(ListaEnc *lista, Produto prod)
{
    Nodo *novo;
    Nodo *aux;

    novo = (Nodo *)malloc(sizeof(Nodo));
    if (novo == NULL)
        return 0;

    novo->dado = prod;
    novo->prox = NULL;

    if (lista->ini == NULL)
    { // lista vazia: o novo nodo é o único (e o início)
        lista->ini = novo;
    }
    else
    {
        aux = lista->ini;
        while (aux->prox != NULL) // percorre até o último nodo
            aux = aux->prox;
        aux->prox = novo;
    }

    return 1;
}

int removerPorCod(ListaEnc *lista, int cod)
{
    Nodo *ant;
    Nodo *aux;

    ant = NULL;
    aux = lista->ini;

    while (aux != NULL && aux->dado.codigo != cod)
    {
        ant = aux;
        aux = aux->prox;
    }

    if (aux == NULL) // não encontrado
        return 0;

    if (ant == NULL) // removendo o primeiro nodo
        lista->ini = aux->prox;
    else // removendo do meio ou do final
        ant->prox = aux->prox;

    free(aux);
    return 1;
}

void destruir(ListaEnc *lista)
{
    Nodo *ant;
    Nodo *aux;
    aux = lista->ini;

    while (aux != NULL)
    {
        ant = aux;
        aux = aux->prox;
        free(ant);
    }

    lista->ini = NULL;
}
int montarReceita(ListaEnc *lista, const char str[])
{
    inicializar(lista);
    int i = 0;
    while (str[i] != '\0')
    {
        Produto prod;
        prod.codigo = str[i] - '0'; // converte char para int
        snprintf(prod.nome, sizeof(prod.nome), "Ingrediente %d", prod.codigo);
        prod.preco = 1.0f; // preço fictício

        if (!inserirFim(lista, prod))
        {
            destruir(lista);
            return 0; // falha na inserção
        }
        i++;
    }
}

int montarReceita(ListaEnc *lista, const char str[])
{
    inicializar(lista);
    int i = 0;
    while (str[i] != '\0')
    {
        Produto prod;
        prod.codigo = str[i];  // converte char para int
        prod.nome[0] = str[i]; // nome fictício
        prod.nome[1] = '\0';
        prod.preco = 0.0f; // preço fictício

        if (!inserirFim(lista, prod))
        {
            destruir(lista);
            return 0; // falha na inserção
        }
        i++;
    }
    return 1; // sucesso
}
