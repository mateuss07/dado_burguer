#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "archive/arquivos.h"
#include "metricas.h"

void mergeSort(
    EntradaHistorico *A,
    EntradaHistorico *Aux,
    int inicio,
    int fim,
    int modo
);

EntradaHistorico *ordenarHistorico(
    const EntradaHistorico *original,
    int n,
    int modo
);

#endif