#ifndef HASH_H
#define HASH_H
#include "metricas.h"
#define HASH_MAX_RECEITA 16 
#define HASH_M_PADRAO 1021

typedef struct NoHash NoHash;
struct NoHash {
    int     codigo;                         
    char    receita[HASH_MAX_RECEITA + 1];   
    NoHash *prox;                            
};

typedef struct {
    NoHash **tabela;     
    int      m;         
    long     n;         
    long     hits;      
    long     misses;   
    long     colisoes;  
} TabelaHash;

int     hashFuncao(int chave, int m);
int     hashInicializar(TabelaHash *t, int m);
void    hashDestruir(TabelaHash *t);
NoHash *hashBuscar(TabelaHash *t, int codigo);
int     hashInserir(TabelaHash *t, int codigo, const char *receita);
double  hashFatorCarga(const TabelaHash *t);
void zerarMetricasHash(TabelaHash *t);
#endif