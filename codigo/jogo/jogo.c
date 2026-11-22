/* ==========================================================================
 *  jogo.c  -  AQUI E ONDE VOCE CODA.   (antes chamado ponte_stub.c)
 *
 *  A interface (ui.c) so chama as funcoes deste arquivo (declaradas em
 *  ponte.h). Hoje cada funcao tem um corpo "de mentira" que devolve um
 *  retrato fixo, so para a janela abrir e funcionar. Va trocando os corpos
 *  um a um, seguindo os marcadores [1] a [10].
 *
 *  ONDE CADA ESTRUTURA DO ENUNCIADO FICA (codigo/estruturas/):
 *    AVL (pedidos) ................ avl.c / avl.h         (ja existe)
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
#include <stdlib.h>
#include <time.h>
#include "ponte.h"
#include "estruturas/heap.h"
#include "jogo/ingredientes.h"
#include "estruturas/avl.h"
#include "estruturas/filaEnc.h"
#include "estruturas/pilhaEnc.h"
#include "estruturas/listaEnc.h"
#include "estruturas/listaCont.h"
#include "estruturas/ordenacao.h"
#include "estruturas/hash.h"
#include "medicao/timer.h"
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

NodoAvl *g_raiz = NULL;   /* raiz da AVL de pedidos (codigo/estruturas/avl.c) */
static ListaContDin *g_historico = NULL;


static HeapMin g_heap_carne, g_heap_ovo, g_heap_bacon;   /* um heap por perecível */
static int     g_qtd[NUM_ING];     /* estoque dos preparados perenes (queijos, cebola, tomate) */
static int     g_turno = 1;        /* turno em andamento (1, 2, 3...) */

static FilaEnc g_fila;       /* clientes (zerada = vazia) */
static PilhaEnc g_pilha;     /* hambúrguer em montagem */
static int g_paciencia;      /* paciência atual do cliente da frente */
static int g_atendidos;      /* clientes atendidos na partida */

static ListaEnc g_receita;
static SituacaoPartida g_situacao = PARTIDA_EM_ANDAMENTO;

static TabelaHash g_hash;   /* cache de receitas (codigo/estruturas/hash.c) */

static EntradaHistorico *g_entrada_atual = NULL;   /* para a interface mostrar o pedido em andamento */
static int g_hist_ord_n = 0;

/* Heap e validade (em turnos) de cada perecível. */
static HeapMin* heap_do(Ingrediente ing)
{
    if (ing == ING_CARNE) return &g_heap_carne;
    if (ing == ING_OVO)   return &g_heap_ovo;
    return &g_heap_bacon;
}

static int validade_de(Ingrediente ing)
{
    if (ing == ING_CARNE) return VALIDADE_CARNE;
    if (ing == ING_OVO)   return VALIDADE_OVO;
    return VALIDADE_BACON;
}

/* Zera o estoque para uma partida nova. Retorna 1 em sucesso. */
static int estoque_zerar(void)
{
    int i;
    heapDestruir(&g_heap_carne);
    heapDestruir(&g_heap_ovo);
    heapDestruir(&g_heap_bacon);
    for (i = 0; i < NUM_ING; i++) g_qtd[i] = 0;
    return heapInicializar(&g_heap_carne) &&
           heapInicializar(&g_heap_ovo)   &&
           heapInicializar(&g_heap_bacon);
}

static void estoque_liberar(void)
{
    heapDestruir(&g_heap_carne);
    heapDestruir(&g_heap_ovo);
    heapDestruir(&g_heap_bacon);
}

/* Preparar: perecível entra no heap com vencimento = turno + validade;
   perene só incrementa a quantidade. Retorna 1 em sucesso. */
static int estoque_preparar(Ingrediente ing)
{
    if (ing_perecivel(ing))
        return heapInserir(heap_do(ing), g_turno + validade_de(ing));
    g_qtd[ing]++;
    return 1;
}

/* Consumir uma unidade ao adicionar no hambúrguer.
   Retorna 0 se não há unidade (heap vazio / quantidade 0). */
static int estoque_consumir(Ingrediente ing)
{
    if (!ing_requer_preparo(ing)) return 1;          /* quantidade infinita */
    if (ing_perecivel(ing)) return heapRemover(heap_do(ing), NULL);  /* topo = vence 1º */
    if (g_qtd[ing] <= 0) return 0;
    g_qtd[ing]--;
    return 1;
}

/* Quantidade para a interface: -1 = ilimitado. */
static int estoque_quantidade(Ingrediente ing)
{
    if (!ing_requer_preparo(ing)) return -1;
    if (ing_perecivel(ing)) return heapTamanho(heap_do(ing));
    return g_qtd[ing];
}

/* Turnos até a próxima unidade vencer; -1 se não é perecível ou está vazio. */
static int estoque_validade_topo(Ingrediente ing)
{
    int venc;
    if (!ing_perecivel(ing)) return -1;
    if (!heapTopo(heap_do(ing), &venc)) return -1;
    return venc - g_turno;
}

/* Início de turno, antes de qualquer ação: descarta os vencidos (venc <= turno). */
static void estoque_descartar_vencidos(void)
{
    heapDescartarVencidos(&g_heap_carne, g_turno);
    heapDescartarVencidos(&g_heap_ovo,   g_turno);
    heapDescartarVencidos(&g_heap_bacon, g_turno);
}

/* Chamar quando uma ação consumiu o turno: passa para o próximo e já descarta. */
static void avancar_turno(void)
{
    g_turno++;
    estoque_descartar_vencidos();
}



int jogo_carregar_pedidos(const PedidoLido *v, size_t n)
{
   Timer t;
    size_t i;

    timer_iniciar(&t);
    for (i = 0; i < n; i++)
        g_raiz = avlInserirPedido(g_raiz, v[i].codigo, v[i].receita);
    g_met.avl_tempo_carga = timer_parar(&t);

    g_met.avl_altura = avlAltura(g_raiz) + 1;   /* vazia = 0, só raiz = 1 */
   
    return 1;
}

/*
int jogo_carregar_historico(const EntradaHistorico *v, size_t n)
{
    (void)v;
    ListaContDin *l = listaCont_criar();
    
    g_met.hist_entradas = (long)n;  
    return 1;
}
*/

static const char* sortear_pedido(int *cod)
{
    Timer t;
    NoHash *h;
    const char *receita;
    int min = avlMenorCod(g_raiz);
    int max = avlMaiorCod(g_raiz);

    do {
        *cod = min + (int)((((long)rand() << 15) | rand()) % (max - min + 1));

        h = hashBuscar(&g_hash, *cod);
        if (h != NULL) {
            g_met.hash_hits++;
            return h->receita;
        }

        timer_iniciar(&t);
        receita = avlBuscarReceita(g_raiz, *cod);
        g_met.avl_tempo_buscas += timer_parar(&t);

        /* TODO(hash): se receita != NULL, inserir (cod, receita) na hash */
    } while (receita == NULL);   /* código dentro do intervalo mas inexistente */

    return receita;
}


int receita_da_frente(void){
    Cliente c;
    destruir(&g_receita);
    if (frente(&g_fila, &c)) {
        montarReceita(&g_receita, c.receita);
        return 1;
    }else{
        return 0;
    }
}

void gastar_turno(void)
{
    avancar_turno();
    g_paciencia--;
    if (g_paciencia <= 0)
        g_situacao = PARTIDA_DERROTA;
}

void atender_cliente(void)
{
    Cliente c;
    desenfileira(&g_fila, &c);
    g_atendidos++;
    destruirPilha(&g_pilha);
    avancar_turno();
    if (estaVaziaFila(&g_fila)) {
        destruir(&g_receita);
        g_situacao = PARTIDA_VITORIA;
    } else {
        g_paciencia = PACIENCIA_MAXIMA;
        receita_da_frente();
    }
}

ResultadoAcao resultado(int ok, const char *txt)
{
    ResultadoAcao r;
    r.ok = ok;
    snprintf(r.mensagem, sizeof r.mensagem, "%s", txt);
    return r;
}


int jogo_iniciar_partida() {
    int i, cod;
    const char *receita;
    Cliente c;

    if (g_raiz == NULL)
        return 0;

    if(g_raiz == NULL)
        return 0;

    if (g_hash.tabela == NULL && !hashInicializar(&g_hash, TAM_HASH))
        return 0;  

    hashZerarContadores(&g_hash);

    g_met.avl_buscas = 0;
    g_met.avl_comparacoes = 0;
    g_met.avl_tempo_buscas = 0;

    g_turno = 1;
    if (!estoque_zerar())
        return 0;

    destruirFila(&g_fila);
    inicializaFila(&g_fila);
    destroiPilha(&g_pilha);
    inicializaPilha(&g_pilha);
    destruir(&g_receita);

    for (i = 0; i < NUM_CLIENTES; i++) {
        receita = sortear_pedido(&cod);
        c.codigo = cod;
        strncpy(c.receita, receita, CLIENTE_TAM_RECEITA - 1);
        c.receita[CLIENTE_TAM_RECEITA - 1] = '\0';
        if (!enfileira(&g_fila, c))
            return 0;
    }

    g_paciencia = PACIENCIA_MAXIMA;
    g_atendidos = 0;
    g_situacao = PARTIDA_EM_ANDAMENTO;
    return receita_da_frente();
}

void jogo_estado(EstadoVisual *e)
{
    int i;
    Cliente c;
    memset(e, 0, sizeof *e);
    
    e->situacao = g_situacao;
    e->turno_atual = g_turno;
    for (i = 0; i < NUM_ING; i++) {
        e->estoque[i] = estoque_quantidade((Ingrediente)i);
        e->validade_topo[i] = estoque_validade_topo((Ingrediente)i);
    }
    e->pontuacao = g_atendidos;
    e->clientes_total = NUM_CLIENTES;
    e->clientes_atendidos = g_atendidos;
    e->clientes_na_fila = tamanhoFila(&g_fila);
    e->paciencia_atual = g_paciencia;
    e->paciencia_maxima = PACIENCIA_MAXIMA;
    if (frente(&g_fila, &c)) {
        e->codigo_pedido = c.codigo;
        strcpy(e->receita, c.receita);
    }
    pilhaParaString(&g_pilha, e->montado, sizeof e->montado);

    for (i = 0; i < NUM_ING; i++) {
        e->estoque[i] = ing_requer_preparo((Ingrediente)i) ? 2 : -1;
        e->validade_topo[i] = -1;
    }
}

void jogo_liberar()
{
    g_raiz = avlDestruir(g_raiz);
    listaCont_destruir(g_historico);
    g_historico = NULL;
    free(g_entrada_atual);
    g_entrada_atual = NULL;
    
    if(g_hash.tabela != NULL)
        hashDestruir(&g_hash);
    destruirFila(&g_fila);
    destroiPilha(&g_pilha);
    destruir(&g_receita);
    estoque_liberar();
}

ResultadoAcao todo(const char *txt)    /* so para os TODOs: pode apagar */
{
    ResultadoAcao r;
    r.ok = 0;
    snprintf(r.mensagem, sizeof r.mensagem, "%s", txt);
    return r;
}


ResultadoAcao jogo_preparar(Ingrediente ing)
{
   char txt[128];

    if (g_situacao != PARTIDA_EM_ANDAMENTO)
        return resultado(0, "A partida já terminou.");
    if (!ing_requer_preparo(ing)) {
        printf(txt, sizeof txt, "%s não precisa de preparo.", ing_nome(ing));
        return resultado(0, txt);
    }
    if (!estoque_preparar(ing))
        return resultado(0, "Sem memória para preparar.");

    if (ing_perecivel(ing))
        printf(txt, sizeof txt, "%s preparado(a): vence em %d turnos.",
                 ing_nome(ing), validade_de(ing));
    else
        printf(txt, sizeof txt, "%s preparado(a).", ing_nome(ing));
    gastar_turno();
    return resultado(1, txt);

}


ResultadoAcao jogo_adicionar(Ingrediente ing) {
    Produto p;
    char txt[128];

    if (g_situacao != PARTIDA_EM_ANDAMENTO)
        return resultado(0, "A partida já terminou.");

    if (topo(&g_pilha, &p) && p.codigo == ing_simbolo(ING_PAO_CIMA))
        return resultado(0, "O hambúrguer já está fechado: remova o pão de cima.");
    
        if (tamanhoPilha(&g_pilha) >= MAX_RECEITA)
        return resultado(0, "O prato está cheio.");

    if (!estoque_consumir(ing)){
        printf(txt, sizeof txt, "Sem %s no estoque: prepare antes.", ing_nome(ing));
        
        return resultado(0, txt);
    }

    p.codigo = ing_simbolo(ing);
    p.nome[0] = ing_simbolo(ing);
    p.nome[1] = '\0';
    p.preco = 0.0f;

    if (!empilha(&g_pilha, p))
        return resultado(0, "Sem memória para adicionar ingrediente.");

    if(ing == ING_PAO_CIMA){
        if(pilhaConfereReceita(&g_pilha, g_receita)){
            atender_cliente();
            return resultado(1, "Cliente atendido com sucesso!");
        }else{
            gastar_turno();
            return resultado(0, "Receita incorreta, cliente insatisfeito.");
        }
    }

    printf(txt, sizeof txt, "%s adicionado(a) ao hambúrguer.", ing_nome(ing));
    gastar_turno();
    return resultado(1, txt);
}



ResultadoAcao jogo_remover_topo()
{
    Produto p;

    if (g_situacao != PARTIDA_EM_ANDAMENTO)
        return resultado(0, "A partida já terminou.");
    if (!desempilha(&g_pilha, &p))
        return resultado(0, "Não há nada para remover.");

    gastar_turno();
    return resultado(1, "Ingrediente do topo descartado.");

}

/* Saida voluntaria (ja funciona com a demo; ajuste ao seu estado real). */
void jogo_desistir()
{
    if(g_situacao == PARTIDA_EM_ANDAMENTO)
        g_situacao = PARTIDA_DESISTENCIA;
}


void jogo_encerrar_partida(const char *nome, int pontuacao)
{
    EntradaHistorico e;
    snprintf(e.nome, sizeof e.nome, "%s", nome);
    e.pontos = pontuacao;

    listaCont_anexar(g_historico, &e);                      /* fim da lista */
    historico_anexar(g_caminho_historico, nome, pontuacao); /* fim do arquivo (append) */
    g_met.hist_entradas = (long)listaCont_tamanho(g_historico);
    
    hashExportarMetricas(&g_hash, &g_met);
}


int jogo_carregar_historico(const EntradaHistorico *v, size_t n)
{
    size_t i;

    listaCont_destruir(g_historico);          /* evita vazamento se chamada de novo */
    g_historico = listaCont_criar();
    if (!g_historico) return 0;

    for (i = 0; i < n; i++) {
        if (!listaCont_anexar(g_historico, &v[i])) {
            listaCont_destruir(g_historico);
            g_historico = NULL;
            return 0;
        }
    }

    g_met.hist_entradas = (long)listaCont_tamanho(g_historico);
    return 1;
}



int historico_ordenar(ModoOrdenacao modo)
{
    EntradaHistorico *v;
    Timer t;
    double tempo = 0.0;
    int n;

    if(!g_historico)
        return 0;

    n = (int)listaCont_tamanho(g_historico);

    free(g_entrada_atual);
    g_entrada_atual = NULL;
    g_hist_ord_n = 0;

    if(n > 0){
        timer_iniciar(&t);
        v = ordenarHistorico(g_historico->dados, n, modo);
        tempo = timer_parar(&t);
        if(!v)
            return 0;
        g_entrada_atual = v;
        g_hist_ord_n = n;
    }

    strcpy(g_met.ord_algoritmo, "Merge Sort");
    g_met.ord_tamanho = (long)n;
    g_met.ord_valida[modo] = 1;
    g_met.ord_tempo[modo] = tempo;
    return 1;

}

int historico_tamanho()
{
    return g_hist_ord_n;
}

int historico_obter(int i, char *nome, size_t cap, int *pontos)
{
    if (i < 0 || i >= g_hist_ord_n) return 0;
    snprintf(nome, cap, "%s", g_entrada_atual[i].nome);
    *pontos = g_entrada_atual[i].pontos;
    return 1;
}

