#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arquivos.h"
#include "metricas.h"
#include "relatorio.h"
#include "ponte.h"
#include "ui.h"

const char *g_caminho_historico = "historico.txt";

int main(int argc, char *argv[])
{
    PedidoLido *pedidos;
    EntradaHistorico *hist;
    size_t np = 0, nh = 0;

    if (argc < 3) {
        fprintf(stderr, "Uso: %s <pedidos> <historico>\n", argv[0]);
        return 1;
    }
    g_caminho_historico = argv[2];
    srand((unsigned)time(NULL));          /* semente unica para os sorteios */

    /* --- Carga inicial: ANTES de abrir o menu (4.1 e 4.2) --- */
    pedidos = pedidos_ler(argv[1], &np);
    if (!pedidos) return 1;
    hist = historico_ler(argv[2], &nh);
    if (!hist) { free(pedidos); return 1; }

    if (!jogo_carregar_pedidos(pedidos, np) ||
        !jogo_carregar_historico(hist, nh)) {
        fprintf(stderr, "Erro na carga inicial.\n");
        free(pedidos); free(hist);
        jogo_liberar();
        return 1;
    }
    free(pedidos);   /* a ponte ja copiou o que precisava */
    free(hist);

    g_met.carga_valida = 1;
    log_atualizar(&g_met);                /* cria medicoes.log */
    printf("Carga concluida: %zu pedidos, %zu entradas de historico.\n", np, nh);

    ui_executar();

    jogo_liberar();
    return 0;
}
