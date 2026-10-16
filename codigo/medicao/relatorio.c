#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "relatorio.h"

Metricas g_met;   /* zerado por ser global */

static void add(char *buf, size_t cap, size_t *pos, const char *fmt, ...)
{
    va_list ap;
    int n;

    if (*pos >= cap) return;
    va_start(ap, fmt);
    n = vsnprintf(buf + *pos, cap - *pos, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    *pos += (size_t)n;
    if (*pos >= cap) *pos = cap - 1;
}

size_t relatorio_formatar(const Metricas *m, char *buf, size_t cap)
{
    size_t pos = 0;
    double media = 0.0, taxa = 0.0, lambda = 0.0;
    long total_acessos;

    if (cap == 0) return 0;
    buf[0] = '\0';

    add(buf, cap, &pos, "=== RELATORIO DE DESEMPENHO ===\n");

    if (m->carga_valida) {
        add(buf, cap, &pos, "-- AVL: carregamento --\n");
        add(buf, cap, &pos, "Nos inseridos: %ld\n", m->avl_nos);
        add(buf, cap, &pos, "Altura resultante: %d\n", m->avl_altura);
        add(buf, cap, &pos, "Rotacoes (insercao): %ld\n", m->avl_rotacoes);
        add(buf, cap, &pos, "Tempo de carregamento: %.6f s\n", m->avl_tempo_carga);
        add(buf, cap, &pos, "-- Historico: carregamento --\n");
        add(buf, cap, &pos, "Entradas carregadas: %ld\n", m->hist_entradas);
    }

    if (m->partida_valida) {
        /* Media por busca; 0 se nao houve nenhuma busca (convencao 5.1). */
        if (m->avl_buscas > 0)
            media = (double)m->avl_comparacoes / (double)m->avl_buscas;

        add(buf, cap, &pos, "-- AVL: buscas durante a partida --\n");
        add(buf, cap, &pos, "Total de buscas: %ld\n", m->avl_buscas);
        add(buf, cap, &pos, "Total de comparacoes: %ld\n", m->avl_comparacoes);
        add(buf, cap, &pos, "Media de comparacoes por busca: %.2f\n", media);
        add(buf, cap, &pos, "Tempo total acumulado: %.6f s\n", m->avl_tempo_buscas);

        total_acessos = m->hash_hits + m->hash_misses;
        if (total_acessos > 0)
            taxa = 100.0 * (double)m->hash_hits / (double)total_acessos;
        if (m->hash_m > 0)
            lambda = (double)m->hash_n / (double)m->hash_m;

        add(buf, cap, &pos, "-- Tabela hash --\n");
        add(buf, cap, &pos, "Tamanho (m): %ld\n", m->hash_m);
        add(buf, cap, &pos, "Entradas ocupadas (n): %ld\n", m->hash_n);
        add(buf, cap, &pos, "Fator de carga (lambda): %.2f\n", lambda);
        add(buf, cap, &pos, "Total de hits: %ld\n", m->hash_hits);
        add(buf, cap, &pos, "Total de misses: %ld\n", m->hash_misses);
        add(buf, cap, &pos, "Taxa de acerto: %.1f%%\n", taxa);
        add(buf, cap, &pos, "Total de colisoes: %ld\n", m->hash_colisoes);
    }

    if (m->ord_valida[ORD_ALFABETICA] || m->ord_valida[ORD_PONTUACAO]) {
        const char *alg = m->ord_algoritmo[0] ? m->ord_algoritmo : "Algoritmo";
        add(buf, cap, &pos, "-- Ordenacao do historico (ao acessar Historico) --\n");
        add(buf, cap, &pos, "Tamanho: %ld entradas\n", m->ord_tamanho);
        if (m->ord_valida[ORD_ALFABETICA])
            add(buf, cap, &pos, "%s (alfabetica): %.6f s\n", alg,
                m->ord_tempo[ORD_ALFABETICA]);
        if (m->ord_valida[ORD_PONTUACAO])
            add(buf, cap, &pos, "%s (pontuacao decrescente): %.6f s\n", alg,
                m->ord_tempo[ORD_PONTUACAO]);
    }

    add(buf, cap, &pos, "================================\n");
    return pos;
}

int log_atualizar(const Metricas *m)
{
    char txt[4096];
    FILE *f;

    relatorio_formatar(m, txt, sizeof txt);
    f = fopen("medicoes.log", "w");
    if (!f) {
        perror("Erro ao gravar medicoes.log");
        return -1;
    }
    fputs(txt, f);
    fclose(f);
    return 0;
}
