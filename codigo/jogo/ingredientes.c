#include "ingredientes.h"

typedef struct {
    char        simbolo;
    const char *nome;
    int         preparo;
    int         perecivel;
} InfoIng;

/* Mesma ordem do enum Ingrediente. */
static const InfoIng TAB[NUM_ING] = {
    { 'z', "Pão (de cima)",  0, 0 },
    { 'k', "Ketchup",        0, 0 },
    { 'm', "Mostarda",       0, 0 },
    { 'p', "Picles",         0, 0 },
    { 'a', "Alface",         0, 0 },
    { 's', "Queijo suíço",   1, 0 },
    { 'q', "Queijo cheddar", 1, 0 },
    { 'c', "Cebola",         1, 0 },
    { 't', "Tomate",         1, 0 },
    { 'n', "Carne",          1, 1 },
    { 'o', "Ovo frito",      1, 1 },
    { 'b', "Bacon",          1, 1 }
};

char ing_simbolo(Ingrediente i)
{
    return (i >= 0 && i < NUM_ING) ? TAB[i].simbolo : '?';
}

const char *ing_nome(Ingrediente i)
{
    return (i >= 0 && i < NUM_ING) ? TAB[i].nome : "?";
}

int ing_requer_preparo(Ingrediente i)
{
    return (i >= 0 && i < NUM_ING) ? TAB[i].preparo : 0;
}

int ing_perecivel(Ingrediente i)
{
    return (i >= 0 && i < NUM_ING) ? TAB[i].perecivel : 0;
}

int ing_de_simbolo(char c)
{
    int i;
    for (i = 0; i < NUM_ING; i++)
        if (TAB[i].simbolo == c) return i;
    return -1;
}
