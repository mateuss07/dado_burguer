#ifndef RELATORIO_H
#define RELATORIO_H

#include <stddef.h>
#include "metricas.h"

/* Gera o texto do Relatorio de Desempenho (mesmo formato do Apendice B).
 * So inclui as secoes cujos dados ja estao validos em *m.
 * Retorna o numero de caracteres escritos em buf. */
size_t relatorio_formatar(const Metricas *m, char *buf, size_t cap);

/* (Re)escreve medicoes.log inteiro a partir de *m. Pode ser chamada quantas
 * vezes forem necessarias (apos a carga, apos cada partida, apos cada
 * ordenacao). Retorna 0 em sucesso, -1 em erro. */
int log_atualizar(const Metricas *m);

#endif
