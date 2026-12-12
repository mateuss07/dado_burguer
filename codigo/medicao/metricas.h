#ifndef METRICAS_H
#define METRICAS_H

typedef enum { ORD_ALFABETICA = 0, ORD_PONTUACAO = 1 } ModoOrdenacao;

typedef struct {
// Carregamento
    int    carga_valida;        
    long   avl_nos;              
    int    avl_altura;            
    long   avl_rotacoes;          
    double avl_tempo_carga;       
    long   hist_entradas;         

    // Partida
    int    partida_valida;        
    long   avl_buscas;            
    long   avl_comparacoes;      
    double avl_tempo_buscas;      
    long   hash_m;              
    long   hash_n;                
    long   hash_hits;
    long   hash_misses;
    long   hash_colisoes;         

    // Ordenacao do historico
    char   ord_algoritmo[32];     
    long   ord_tamanho;          
    int    ord_valida[2];         
    double ord_tempo[2];          
} Metricas;

extern Metricas g_met;            

#endif
