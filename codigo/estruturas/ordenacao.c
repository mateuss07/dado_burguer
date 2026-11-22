/* ordenacao.c - TODO(grupo): ORDENACAO DO HISTORICO (enunciado 3.1 e 5.2)
 * (arquivo vazio de proposito: implemente aqui; declare em ordenacao.h) */
#include "ordenacao.h"
#include <stdlib.h>
#include <string.h>
#include "timer.h"
#include "archive/arquivos.h"

int menorOuIgual(EntradaHistorico a, EntradaHistorico b, int modo) {
    if (modo == ORD_PONTUACAO) { 
        return a.pontos >= b.pontos;
    } else { 
        return strcmp(a.nome, b.nome) <= 0;
    }
}
void merge(EntradaHistorico* A, EntradaHistorico* Aux, int inicio, int meio, int fim, int modo) {
    int i = inicio;
    int j = meio + 1;
    int k = inicio;

    while (i <= meio && j <= fim) {
        if (menorOuIgual(A[i], A[j], modo)) {
            Aux[k++] = A[i++];
        } else {
            Aux[k++] = A[j++];
        }
    }

    while (i <= meio) {
        Aux[k++] = A[i++];
    }

    while (j <= fim) {
        Aux[k++] = A[j++];
    }

    for (i = inicio; i <= fim; i++) {
        A[i] = Aux[i];
    }
}
void mergeSort(EntradaHistorico* A, EntradaHistorico* Aux, int inicio, int fim, int modo) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        mergeSort(A, Aux, inicio, meio, modo);
        mergeSort(A, Aux, meio + 1, fim, modo);
        merge(A, Aux, inicio, meio, fim, modo);
    }
}
EntradaHistorico* ordenarHistorico(const EntradaHistorico* original, int n, int modo) {
    if (n <= 0 || original == NULL)
        return NULL;

    EntradaHistorico* copia = malloc(n * sizeof(EntradaHistorico));
    if (copia == NULL)
        return NULL;

    memcpy(copia, original, n * sizeof(EntradaHistorico));

    EntradaHistorico* aux = malloc(n * sizeof(EntradaHistorico));
    if (aux == NULL) {
        free(copia);
        return NULL;
    }

    mergeSort(copia, aux, 0, n - 1, modo);

    free(aux);
    return copia;
}
