#ifndef ARQUIVOS_H
#define ARQUIVOS_H
#include <stddef.h>


#define MAX_RECEITA 15   /* o enunciado fala em 5 a 7; folga para seguranca */
#define MAX_NOME    31

/* Caminho do arquivo de historico (argv[2]); definido em main.c. */
extern const char *g_caminho_historico;

/* ---- Pedidos (arquivo de 2 linhas por pedido: codigo / receita) ---- */
typedef struct {
    int  codigo;
    char receita[MAX_RECEITA + 1];   /* simbolos de baixo para cima, ex. "nkmpz" */
} PedidoLido;

/* Le TODO o arquivo para um vetor alocado dinamicamente (o tamanho nao e
 * assumido). Retorna NULL em erro (mensagem em stderr). Quem chama faz free(). */
PedidoLido *pedidos_ler(const char *caminho, size_t *n);

/* ---- Historico (nome + pontuacao) ---- */
typedef struct {
    char nome[MAX_NOME + 1];
    int  pontos;
} EntradaHistorico;

/* Arquivo inexistente NAO e erro: devolve vetor vazio (n = 0), como pede o
 * enunciado. Retorna NULL so em erro real. Quem chama faz free(). */
EntradaHistorico *historico_ler(const char *caminho, size_t *n);

/* Acrescenta UMA linha ao final do arquivo (modo append: preserva as
 * partidas anteriores). Retorna 0 em sucesso, -1 em erro. */
int historico_anexar(const char *caminho, const char *nome, int pontos);

#endif
