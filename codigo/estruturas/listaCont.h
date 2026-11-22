#ifndef LISTA_CONT_H
#define LISTA_CONT_H
#include <stddef.h> 
#include "avl.h"
#include "ingredientes.h"
#include "arquivos.h"

/* TODO(grupo): LISTA CONTIGUA - historico de partidas (enunciado 4.2)
 * - vetor alocado dinamicamente (cresce conforme o arquivo); nao assumir tamanho
 * - cada entrada: nome + pontuacao
 * - nova partida: acrescentar ao FIM (e gravar no arquivo, sem apagar antes)
 * - acesso por indice em O(1) (os algoritmos de ordenacao dependem disso) */

typedef struct {
    EntradaHistorico *dados;
    size_t            n;     /* entradas usadas */
    size_t            cap;   /* capacidade alocada */
} ListaContDin;

ListaContDin           *listaCont_criar(void);
void                    listaCont_destruir(ListaContDin *l);
int                     listaCont_anexar(ListaContDin *l, const EntradaHistorico *e);  // 1 ok, 0 erro 
size_t                  listaCont_tamanho(const ListaContDin *l);
const EntradaHistorico *listaCont_obter(const ListaContDin *l, size_t i);              // NULL se fora
ListaContDin           *listaCont_copiar(const ListaContDin *l);                       // copia p/ ordenar 

#endif

