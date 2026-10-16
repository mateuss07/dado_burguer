/* ==========================================================================
 *  jogo.c  -  AQUI E ONDE VOCE CODA.   (antes chamado ponte_stub.c)
 *
 *  A interface (ui.c) so chama as funcoes deste arquivo (declaradas em
 *  ponte.h). Hoje cada funcao tem um corpo "de mentira" que devolve um
 *  retrato fixo, so para a janela abrir e funcionar. Va trocando os corpos
 *  um a um, seguindo os marcadores [1] a [10].
 *
 *  ONDE CADA ESTRUTURA DO ENUNCIADO FICA (codigo/estruturas/):
 *    AVL (pedidos) ................ abp.c / abp.h         (ja existe)
 *    Fila (clientes) .............. filaEnc.c / .h        (ja existe)
 *    Pilha (hamburguer) ........... pilhaEnc.c / .h       (ja existe)
 *    Lista encadeada (receita) .... listaEnc.c / .h       (ja existe)
 *    Tabela hash (cache) .......... hash.c / .h           (VAZIO: criar)
 *    Heap minimo (pereciveis) ..... heap.c / .h           (VAZIO: criar)
 *    Lista contigua (historico) ... listaCont.c / .h      (VAZIO: criar)
 *    Ordenacao do historico ....... ordenacao.c / .h      (VAZIO: criar)
 *    Timer (professor) ............ ../medicao/timer.c/.h (pronto)
 *
 *  Quem preenche as metricas: voces, dentro destas funcoes, escrevendo em
 *  g_met (ver medicao/metricas.h). O relatorio e o log saem sozinhos.
 *
 *  Para usar uma estrutura, e so dar #include "arquivo.h" aqui embaixo:
 *  o Makefile ja enxerga todas as subpastas de codigo/.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>
#include "ponte.h"
/* TODO(grupo): #include "abp.h", "filaEnc.h", "pilhaEnc.h", "listaEnc.h",
 *              "hash.h", "heap.h", "listaCont.h", "ordenacao.h", "timer.h" */

/* --------------------------------------------------------------------------
 *  PARAMETROS CONFIGURAVEIS (enunciado 3.2)  -  VOCES DECIDEM E JUSTIFICAM
 *  NO RELATORIO. Valores abaixo sao PROVISORIOS (iguais ao exemplo do PDF).
 *  Hoje nenhum deles e usado: use-os quando implementarem a partida.
 * ------------------------------------------------------------------------ */
#define PACIENCIA_MAXIMA    15   /* turnos do cliente da frente            */
#define NUM_CLIENTES         8   /* clientes por partida                   */
#define VALIDADE_CARNE       3   /* turnos ate vencer (perecivel)          */
#define VALIDADE_OVO         2
#define VALIDADE_BACON       3
#define TAM_HASH           101   /* m da tabela hash                       */

static int demo_pedindo_desistencia = 0;   /* so da demonstracao: pode apagar */

/* ==========================================================================
 *  [1] CARGA DOS PEDIDOS  (chamada por main, ANTES do menu)
 *      Estrutura: AVL.  Inserir os n pedidos de v[] (codigo + receita).
 *      Cronometrar so as insercoes (timer).
 *      Preencher: g_met.avl_nos, avl_altura, avl_rotacoes, avl_tempo_carga
 *      Dica de projeto: cada receita vira uma lista encadeada (4.4).
 * ========================================================================== */
int jogo_carregar_pedidos(const PedidoLido *v, size_t n)
{
    (void)v; (void)n;
    /* TODO(grupo) */
    return 1;
}

/* ==========================================================================
 *  [2] CARGA DO HISTORICO  (chamada por main, ANTES do menu)
 *      Estrutura: lista contigua alocada dinamicamente (listaCont.c).
 *      Copiar as n entradas (nome + pontos) de v[].
 *      Preencher: g_met.hist_entradas  (tamanho da SUA lista)
 * ========================================================================== */
int jogo_carregar_historico(const EntradaHistorico *v, size_t n)
{
    (void)v;
    /* TODO(grupo): copiar para a lista contigua dinamica */
    g_met.hist_entradas = (long)n;   /* TODO: usar o tamanho da SUA lista */
    return 1;
}

/* ==========================================================================
 *  [3] INICIAR PARTIDA  (botao "Novo jogo")
 *      - Montar a FILA com NUM_CLIENTES clientes, cada um com um codigo de
 *        pedido sorteado (rand() % ...) e buscado: HASH primeiro (hit),
 *        se nao achar -> AVL (miss) e insere na hash.
 *      - Criar a PILHA vazia, os 3 HEAPS vazios (carne, ovo, bacon),
 *        zerar turno, paciencia e os contadores da partida.
 *      Retorna 1 em sucesso.
 * ========================================================================== */
int jogo_iniciar_partida(void)
{
    demo_pedindo_desistencia = 0;
    /* TODO(grupo) */
    return 1;
}

/* ==========================================================================
 *  [4] RETRATO DO JOGO  (chamada a CADA QUADRO; nao gasta turno)
 *      Preencher *e a partir das suas estruturas: turno, pontuacao,
 *      paciencia do cliente da frente, codigo e receita do pedido,
 *      "montado" (pilha de baixo para cima), estoque[] e validade_topo[]
 *      (tamanho/topo de cada heap). Ver os campos em ponte.h.
 *      Quando a situacao vira VITORIA/DERROTA, a interface chama [8].
 * ========================================================================== */
void jogo_estado(EstadoVisual *e)
{
    int i;
    memset(e, 0, sizeof *e);
    /* --- retrato FIXO de demonstracao: APAGUE quando implementar --- */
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

static ResultadoAcao todo(const char *txt)    /* so para os TODOs: pode apagar */
{
    ResultadoAcao r;
    r.ok = 0;
    snprintf(r.mensagem, sizeof r.mensagem, "%s", txt);
    return r;
}

/* ==========================================================================
 *  [5] PREPARAR INGREDIENTE  (gasta 1 turno se r.ok == 1)
 *      Estrutura: HEAP MINIMO (um por perecivel: carne, ovo, bacon),
 *      prioridade = turno de vencimento = turno de preparo + validade.
 *      Perenes (queijos, cebola, tomate): so incrementam o estoque.
 *      Lembrar: no inicio de CADA turno descartar do topo dos heaps o que
 *      venceu (vencimento <= turno atual).
 * ========================================================================== */
ResultadoAcao jogo_preparar(Ingrediente ing)
{
    (void)ing;
    return todo("TODO(grupo): implementar jogo_preparar (heap / estoque)");
}

/* ==========================================================================
 *  [6] ADICIONAR AO HAMBURGUER  (gasta 1 turno se r.ok == 1)
 *      Estrutura: PILHA (empilha). Perecivel: retira o topo do heap.
 *      ING_PAO_CIMA fecha o hamburguer: comparar a pilha (de baixo para
 *      cima) com a LISTA ENCADEADA da receita; se igual, cliente atendido
 *      (desenfileira, proximo cliente, pontuacao++). Nao empilhar nada
 *      depois do pao de cima. Se acabar a fila: PARTIDA_VITORIA.
 * ========================================================================== */
ResultadoAcao jogo_adicionar(Ingrediente ing)
{
    (void)ing;
    return todo("TODO(grupo): implementar jogo_adicionar (pilha)");
}

/* ==========================================================================
 *  [7] REMOVER O TOPO DO HAMBURGUER  (gasta 1 turno se r.ok == 1)
 *      Estrutura: PILHA (desempilha). O ingrediente removido e descartado
 *      (nao volta ao estoque).
 * ========================================================================== */
ResultadoAcao jogo_remover_topo(void)
{
    return todo("TODO(grupo): implementar jogo_remover_topo (pilha)");
}

/* Saida voluntaria (ja funciona com a demo; ajuste ao seu estado real). */
void jogo_desistir(void)
{
    demo_pedindo_desistencia = 1;
}

/* ==========================================================================
 *  [8] ENCERRAR PARTIDA  (chamada UMA vez: vitoria, derrota ou desistencia)
 *      - Acrescentar (nome, pontuacao) ao FIM da lista contigua e gravar
 *        no arquivo:  historico_anexar(g_caminho_historico, nome, pontuacao)
 *        (nao apague as partidas anteriores).
 *      - Preencher as metricas da partida em g_met:
 *          avl_buscas, avl_comparacoes, avl_tempo_buscas,
 *          hash_m, hash_n, hash_hits, hash_misses, hash_colisoes
 *        (acumule durante a partida; aqui so deposita os totais).
 * ========================================================================== */
void jogo_encerrar_partida(const char *nome, int pontuacao)
{
    (void)nome; (void)pontuacao;
    /* TODO(grupo) */
}

/* ==========================================================================
 *  [9] HISTORICO ORDENADO  (tela "Historico")
 *      historico_ordenar: copiar a lista contigua (a original e o arquivo
 *        NAO mudam), ordenar a copia (ORD_ALFABETICA ou ORD_PONTUACAO,
 *        decrescente) e cronometrar so o algoritmo (a copia fica de fora).
 *        Preencher g_met.ord_algoritmo, ord_tamanho, ord_valida[modo],
 *        ord_tempo[modo].  Retorna 1 em sucesso.
 *      historico_tamanho / historico_obter: acesso por indice a COPIA
 *        ordenada (a interface usa para desenhar a lista).
 * ========================================================================== */
int historico_ordenar(ModoOrdenacao modo)
{
    (void)modo;
    /* TODO(grupo) */
    return 0;
}

int historico_tamanho(void)
{
    return 0;   /* TODO(grupo) */
}

int historico_obter(int i, char *nome, size_t cap, int *pontos)
{
    (void)i; (void)nome; (void)cap; (void)pontos;
    return 0;   /* TODO(grupo) */
}

/* ==========================================================================
 *  [10] LIBERAR TUDO  (chamada antes de sair)
 *       free/destruir: AVL, lista contigua, copia ordenada, fila, pilha,
 *       heaps, hash...
 * ========================================================================== */
void jogo_liberar(void)
{
    /* TODO(grupo) */
}
