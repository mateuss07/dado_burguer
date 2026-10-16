#ifndef METRICAS_H
#define METRICAS_H

/* Container das metricas exigidas na Secao 5 do enunciado.
 *
 * ATENCAO: quem CONTA (comparacoes, rotacoes, colisoes, hits/misses, tempos)
 * e o codigo do grupo, dentro das proprias estruturas. Este struct so guarda
 * os numeros finais para que o relatorio/log possa ser formatado. */

typedef enum { ORD_ALFABETICA = 0, ORD_PONTUACAO = 1 } ModoOrdenacao;

typedef struct {
    /* --- Carregamento (5.1) --- */
    int    carga_valida;          /* 1 depois que a carga inicial terminou  */
    long   avl_nos;               /* nos inseridos                          */
    int    avl_altura;            /* vazia = 0, so raiz = 1                 */
    long   avl_rotacoes;          /* rotacao dupla = 2 simples              */
    double avl_tempo_carga;       /* segundos                               */
    long   hist_entradas;         /* entradas na lista contigua             */

    /* --- Partida (5.2) --- */
    int    partida_valida;        /* a interface liga isto ao fim da partida */
    long   avl_buscas;            /* buscas feitas na AVL (misses da hash)  */
    long   avl_comparacoes;       /* total de comparacoes nessas buscas     */
    double avl_tempo_buscas;      /* segundos acumulados                    */
    long   hash_m;                /* tamanho da tabela                      */
    long   hash_n;                /* entradas ocupadas                      */
    long   hash_hits;
    long   hash_misses;
    long   hash_colisoes;         /* 1 por insercao que gera conflito       */

    /* --- Ordenacao do historico (5.2 item 3) --- */
    char   ord_algoritmo[32];     /* ex.: "Merge Sort"                      */
    long   ord_tamanho;           /* entradas ordenadas                     */
    int    ord_valida[2];         /* indexado por ModoOrdenacao             */
    double ord_tempo[2];          /* segundos, indexado por ModoOrdenacao   */
} Metricas;

extern Metricas g_met;            /* definido em relatorio.c */

#endif
