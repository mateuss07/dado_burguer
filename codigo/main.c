#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arquivos.h"
#include "metricas.h"
#include "relatorio.h"
#include "ponte.h"
#include "ui.h"

/* Arquivos usados quando o programa e aberto SEM argumentos
 * (clicando em Run / F5 / make run). Relativos a pasta do projeto. */
#define ARQ_PEDIDOS_PADRAO   "dados/pedidos.txt"
#define ARQ_HISTORICO_PADRAO "dados/historico.txt"

const char *g_caminho_historico = ARQ_HISTORICO_PADRAO;

/* ---------------------------------------------------------------------------
 *  argc / argv em 3 linhas:
 *    argc = quantas "palavras" foram digitadas ao chamar o programa
 *    argv = essas palavras, como vetor de strings (argv[0] e o proprio .exe)
 *
 *    jogo.exe                                   -> argc = 1  (usa os padroes)
 *    jogo.exe pedidos_final.txt historico_final.txt
 *                                               -> argc = 3
 *                                                  argv[1] = pedidos_final.txt
 *                                                  argv[2] = historico_final.txt
 *
 *  O enunciado EXIGE que a versao final dos arquivos entre por argv (na
 *  apresentacao o professor roda com os nomes dele), entao isso continua
 *  funcionando. Mas no dia a dia voce nao precisa digitar nada.
 * ------------------------------------------------------------------------ */
int main(int argc, char *argv[])
{
    const char *arq_pedidos   = ARQ_PEDIDOS_PADRAO;
    const char *arq_historico = ARQ_HISTORICO_PADRAO;
    PedidoLido *pedidos;
    EntradaHistorico *hist;
    size_t np = 0, nh = 0;

    if (argc >= 3) {                       /* nomes passados na linha de comando */
        arq_pedidos   = argv[1];
        arq_historico = argv[2];
    } else if (argc == 2) {                /* so um nome: ambiguo, avisa */
        fprintf(stderr, "Uso: %s [pedidos] [historico]\n"
                        "(sem argumentos usa %s e %s)\n",
                argv[0], ARQ_PEDIDOS_PADRAO, ARQ_HISTORICO_PADRAO);
        return 1;
    }
    g_caminho_historico = arq_historico;
    srand((unsigned)time(NULL));          /* semente unica para os sorteios */

    /* --- Carga inicial: ANTES de abrir o menu (4.1 e 4.2) --- */
    pedidos = pedidos_ler(arq_pedidos, &np);
    if (!pedidos) return 1;
    hist = historico_ler(arq_historico, &nh);
    if (!hist) { free(pedidos); return 1; }

    /*
    if (!jogo_carregar_pedidos(pedidos, np) ||
        !jogo_carregar_historico(hist, nh)) {
        fprintf(stderr, "Erro na carga inicial.\n");
        free(pedidos); free(hist);
        jogo_liberar();
        return 1;
    }
    */

    free(pedidos);   /* a ponte ja copiou o que precisava */
    free(hist);

    g_met.carga_valida = 1;
    log_atualizar(&g_met);                /* cria medicoes.log */
    printf("Carga concluida: %zu pedidos, %zu entradas de historico.\n", np, nh);

    ui_executar();

    jogo_liberar();
    return 0;
}
