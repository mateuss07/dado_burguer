#ifndef HEAP_H
#define HEAP_H

typedef struct {
    int *v;     /* v[0] = menor vencimento */
    int  n;     /* elementos usados        */
    int  cap;   /* capacidade alocada      */
} HeapMin;
 
int  heapInicializar(HeapMin *h);                  /* 1 ok, 0 sem memória          */
void heapDestruir(HeapMin *h);                     /* libera e deixa o heap vazio  */
int  heapInserir(HeapMin *h, int vencimento);      /* 1 ok, 0 sem memória          */
int  heapTopo(const HeapMin *h, int *vencimento);  /* 1 se existe topo (não remove)*/
int  heapRemover(HeapMin *h, int *vencimento);     /* remove o topo; 0 se vazio    */
int  heapTamanho(const HeapMin *h);
int  heapDescartarVencidos(HeapMin *h, int turno); /* remove topos com venc <= turno; retorna quantos descartou     */
 
void heapSubir(HeapMin *h, int i);                  /* corrige a posição do elemento i (subindo) */
void heapDescer(HeapMin *h, int i);                 /* corrige a posição do elemento i (descendo) */
#endif