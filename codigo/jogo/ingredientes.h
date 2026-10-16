#ifndef INGREDIENTES_H
#define INGREDIENTES_H

/* Tabela 1 do enunciado. A ordem do enum define a ordem dos vetores usados
   pela interface (estoque[], validade_topo[], etc.). */
typedef enum {
    ING_PAO_CIMA = 0,
    ING_KETCHUP,
    ING_MOSTARDA,
    ING_PICLES,
    ING_ALFACE,
    ING_QUEIJO_SUICO,
    ING_QUEIJO_CHEDDAR,
    ING_CEBOLA,
    ING_TOMATE,
    ING_CARNE,
    ING_OVO,
    ING_BACON,
    NUM_ING
} Ingrediente;

char        ing_simbolo(Ingrediente i);          /* 'z','k','m',...        */
const char *ing_nome(Ingrediente i);             /* "Carne", "Bacon", ...  */
int         ing_requer_preparo(Ingrediente i);   /* 1 se precisa preparar  */
int         ing_perecivel(Ingrediente i);        /* 1 se vence (heap)      */
int         ing_de_simbolo(char c);              /* indice ou -1 se invalido */

#endif
