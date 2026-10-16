/* ==========================================================================
 *  ponte_stub.c  ESQUELETO. O grupo substitui cada corpo pelo seu codigo.
 *
 *  Hoje devolve um retrato fixo ("demo") so para voce ver a interface
 *  funcionando. Nenhuma estrutura de dados e usada aqui.
 *  Quando implementar de verdade, APAGUE este arquivo (ou renomeie para
 *  jogo.c) e remova o stub do Makefile.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>
#include "ponte.h"

static int demo_pedindo_desistencia = 0;

int jogo_carregar_pedidos(const PedidoLido *v, size_t n)
{
    (void)v; (void)n;
    /* TODO(grupo): inserir na AVL, cronometrar, preencher g_met.avl_* */
    return 1;
}

int jogo_carregar_historico(const EntradaHistorico *v, size_t n)
{
    (void)v;
    /* TODO(grupo): copiar para a lista contigua dinamica */
    g_met.hist_entradas = (long)n;   /* TODO: usar o tamanho da SUA lista */
    return 1;
}

int jogo_iniciar_partida(void)
{
    demo_pedindo_desistencia = 0;
    /* TODO(grupo): montar fila, zerar pilha, heaps e contadores da partida */
    return 1;
}

void jogo_estado(EstadoVisual *e)
{
    int i;
    memset(e, 0, sizeof *e);
    /* --- retrato FIXO de demonstracao --- */
    e->situacao = demo_pedindo_desistencia ? PARTIDA_DESISTENCIA
                                           : PARTIDA_EM_ANDAMENTO;
    e->turno_atual = 3;
    e->pontuacao = 1;
    e->clientes_total = 8;
    e->clientes_atendidos = 1;
    e->clientes_na_fila = 7;
    e->paciencia_atual = 9;
    e->paciencia_maxima = 15;
    e->codigo_pedido = 1001;
    strcpy(e->receita, "nkmpz");
    strcpy(e->montado, "nk");
    for (i = 0; i < NUM_ING; i++) {
        e->estoque[i] = ing_requer_preparo((Ingrediente)i) ? 2 : -1;
        e->validade_topo[i] = -1;
    }
    e->estoque[ING_BACON] = 0;
    e->validade_topo[ING_CARNE] = 2;
}

static ResultadoAcao todo(const char *txt)
{
    ResultadoAcao r;
    r.ok = 0;
    snprintf(r.mensagem, sizeof r.mensagem, "%s", txt);
    return r;
}

ResultadoAcao jogo_preparar(Ingrediente ing)
{
    (void)ing;
    return todo("TODO(grupo): implementar jogo_preparar (heap / estoque)");
}

ResultadoAcao jogo_adicionar(Ingrediente ing)
{
    (void)ing;
    return todo("TODO(grupo): implementar jogo_adicionar (pilha)");
}

ResultadoAcao jogo_remover_topo(void)
{
    return todo("TODO(grupo): implementar jogo_remover_topo (pilha)");
}

void jogo_desistir(void)
{
    demo_pedindo_desistencia = 1;
}

void jogo_encerrar_partida(const char *nome, int pontuacao)
{
    (void)nome; (void)pontuacao;
    /* TODO(grupo): lista contigua + historico_anexar() + metricas da partida */
}

int historico_ordenar(ModoOrdenacao modo)
{
    (void)modo;
    /* TODO(grupo): copiar, ordenar com o algoritmo escolhido, cronometrar */
    return 0;
}

int historico_tamanho(void)
{
    return 0;
}

int historico_obter(int i, char *nome, size_t cap, int *pontos)
{
    (void)i; (void)nome; (void)cap; (void)pontos;
    return 0;
}

void jogo_liberar(void)
{
    /* TODO(grupo): liberar AVL, lista, fila, heaps, hash... */
}
