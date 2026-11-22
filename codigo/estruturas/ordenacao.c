#include "ordenacao.h"
#include <stdlib.h>
#include <string.h>
#include "timer.h"
#include "metricas.h"
#include "archive/arquivos.h"

int menorOuIgual(
    EntradaHistorico a,
    EntradaHistorico b,
    int modo
) {
    if (modo == ORD_PONTUACAO)
        return a.pontos >= b.pontos;

    return strcmp(a.nome, b.nome) <= 0;
}

void merge(
    EntradaHistorico *A,
    EntradaHistorico *Aux,
    int inicio,
    int meio,
    int fim,
    int modo
) {
    int i = inicio;
    int j = meio + 1;
    int k = inicio;

    while (i <= meio && j <= fim) {
        if (menorOuIgual(A[i], A[j], modo))
            Aux[k++] = A[i++];
        else
            Aux[k++] = A[j++];
    }

    while (i <= meio)
        Aux[k++] = A[i++];

    while (j <= fim)
        Aux[k++] = A[j++];

    for (i = inicio; i <= fim; i++)
        A[i] = Aux[i];
}

void mergeSort(
    EntradaHistorico *A,
    EntradaHistorico *Aux,
    int inicio,
    int fim,
    int modo
) {
    if (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;

        mergeSort(A, Aux, inicio, meio, modo);
        mergeSort(A, Aux, meio + 1, fim, modo);

        merge(A, Aux, inicio, meio, fim, modo);
    }
}

EntradaHistorico *ordenarHistorico(
    const EntradaHistorico *original,
    int n,
    int modo
) {
    Timer timer;
    double tempo;

    EntradaHistorico *copia;
    EntradaHistorico *aux;

    if (n <= 0 || original == NULL ||
        (modo != ORD_ALFABETICA && modo != ORD_PONTUACAO))
        return NULL;

    if ((size_t)n > ((size_t)-1) / sizeof(EntradaHistorico))
        return NULL;

    copia = malloc((size_t)n * sizeof(EntradaHistorico));

    if (copia == NULL)
        return NULL;

    memcpy(copia, original, (size_t)n * sizeof(EntradaHistorico));

    aux = malloc((size_t)n * sizeof(EntradaHistorico));

    if (aux == NULL) {
        free(copia);
        return NULL;
    }

    /*
     * A alocação e a cópia ficam fora do cronômetro.
     * Somente o Merge Sort é medido.
     */

    timer_iniciar(&timer);

    mergeSort(copia, aux, 0, n - 1, modo);

    tempo = timer_parar(&timer);

    g_met.ord_tempo[modo] = tempo;
    g_met.ord_valida[modo] = 1;
    g_met.ord_tamanho = n;

    strncpy(
        g_met.ord_algoritmo,
        "Merge Sort",
        sizeof g_met.ord_algoritmo - 1
    );

    g_met.ord_algoritmo[
        sizeof g_met.ord_algoritmo - 1
    ] = '\0';

    free(aux);

    return copia;
}