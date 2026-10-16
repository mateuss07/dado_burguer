#ifndef PONTE_H
#define PONTE_H

/* ==========================================================================
 *  PONTE  entre a interface (ui.c, raylib) e as estruturas de dados do grupo
 * ==========================================================================
 *  A interface NAO conhece AVL, hash, heap, pilha, fila nem listas. Ela so:
 *    - desenha o que estiver em EstadoVisual (um "retrato" do jogo);
 *    - avisa o que o jogador clicou (preparar / adicionar / remover).
 *
 *  Tudo abaixo e IMPLEMENTADO PELO GRUPO (ver ponte_stub.c, que traz so
 *  esqueletos com TODO). E la que entram o codigo das aulas, a logica de
 *  turnos/paciencia/validade e a contagem das metricas.
 * ========================================================================== */

#include <stddef.h>
#include "ingredientes.h"
#include "arquivos.h"
#include "metricas.h"

#define MAX_MONTADO 63

typedef enum {
    PARTIDA_EM_ANDAMENTO = 0,
    PARTIDA_VITORIA,
    PARTIDA_DERROTA,
    PARTIDA_DESISTENCIA
} SituacaoPartida;

/* Retrato do jogo para desenhar. Todos os vetores de simbolos sao strings C
 * escritas DE BAIXO PARA CIMA (o pao de baixo nunca aparece: ja esta no prato). */
typedef struct {
    SituacaoPartida situacao;
    int  turno_atual;
    int  pontuacao;                 /* clientes atendidos ate agora        */
    int  clientes_total;            /* total da partida                    */
    int  clientes_atendidos;
    int  clientes_na_fila;          /* esperando, INCLUINDO o da frente    */
    int  paciencia_atual;           /* do cliente da frente (turnos)       */
    int  paciencia_maxima;
    int  codigo_pedido;             /* pedido do cliente da frente         */
    char receita[MAX_RECEITA + 1];  /* ex.: "nkmpz"                        */
    char montado[MAX_MONTADO + 1];  /* conteudo atual da pilha, ex.: "nk"  */
    int  estoque[NUM_ING];          /* -1 = ilimitado; senao quantidade    */
    int  validade_topo[NUM_ING];    /* turnos ate a proxima unidade vencer;
                                       -1 se nao for perecivel ou vazio    */
} EstadoVisual;

typedef struct {
    int  ok;                        /* 1 = acao realizada (gastou um turno) */
    char mensagem[128];             /* feedback exibido ao jogador          */
} ResultadoAcao;

/* ---------- Carga inicial (chamadas por main, antes do menu) ---------- */

/* Insere os pedidos na AVL e PREENCHE em g_met: avl_nos, avl_altura,
 * avl_rotacoes e avl_tempo_carga (cronometre so as insercoes, com timer.h).
 * Retorna 1 em sucesso. */
int jogo_carregar_pedidos(const PedidoLido *v, size_t n);

/* Copia as entradas para a lista contigua alocada dinamicamente e PREENCHE
 * g_met.hist_entradas. Retorna 1 em sucesso. */
int jogo_carregar_historico(const EntradaHistorico *v, size_t n);

/* ---------- Partida ---------- */

/* Monta a fila de clientes, zera pilha/heaps/hash-stats da partida, etc.
 * Retorna 1 em sucesso. */
int  jogo_iniciar_partida(void);

/* Preenche *e com o retrato atual. Chamada TODO quadro; deve ser barata
 * e nao gastar turno. */
void jogo_estado(EstadoVisual *e);

/* Cada uma gasta 1 turno quando r.ok == 1. A logica (heap, pilha, validade,
 * paciencia, verificacao da receita ao fechar com o pao) e do grupo. */
ResultadoAcao jogo_preparar(Ingrediente ing);
ResultadoAcao jogo_adicionar(Ingrediente ing);
ResultadoAcao jogo_remover_topo(void);

/* Saida voluntaria: a proxima jogo_estado() deve devolver PARTIDA_DESISTENCIA. */
void jogo_desistir(void);

/* Chamada UMA vez quando a partida termina (vitoria, derrota ou desistencia).
 * O grupo deve: acrescentar (nome, pontuacao) a lista contigua, chamar
 * historico_anexar(g_caminho_historico, nome, pontuacao) e preencher em g_met
 * as metricas da partida (avl_buscas, avl_comparacoes, avl_tempo_buscas,
 * hash_m, hash_n, hash_hits, hash_misses, hash_colisoes).
 * (A interface liga g_met.partida_valida e regrava medicoes.log depois.) */
void jogo_encerrar_partida(const char *nome, int pontuacao);

/* ---------- Historico ---------- */

/* Ordena UMA COPIA do historico (a lista original e o arquivo nao mudam),
 * cronometrando so o algoritmo (a copia fica fora do intervalo). Preenche
 * g_met.ord_algoritmo, ord_tamanho, ord_valida[modo], ord_tempo[modo].
 * Retorna 1 em sucesso. */
int  historico_ordenar(ModoOrdenacao modo);

/* Tamanho da copia ordenada e acesso por indice (O(1)) a ela. */
int  historico_tamanho(void);
int  historico_obter(int i, char *nome, size_t cap, int *pontos);

/* Libera tudo (AVL, lista, copia ordenada...). Chamada antes de sair. */
void jogo_liberar(void);

#endif
