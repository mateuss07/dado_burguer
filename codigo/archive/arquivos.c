#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include "arquivos.h"
#include "ingredientes.h"

/* Le a proxima linha nao vazia, sem \r\n e sem espacos nas pontas.
 * Retorna 1 se leu algo, 0 no fim do arquivo. */
static int proxima_linha(FILE *f, char *linha, size_t cap)
{
    while (fgets(linha, (int)cap, f)) {
        size_t n = strlen(linha);
        size_t ini = 0;
        while (n > 0 && isspace((unsigned char)linha[n - 1])) n--;
        linha[n] = '\0';
        while (linha[ini] && isspace((unsigned char)linha[ini])) ini++;
        if (ini > 0) memmove(linha, linha + ini, n - ini + 1);
        if (linha[0] != '\0') return 1;
    }
    return 0;
}

static int receita_valida(const char *s)
{
    size_t i, n = strlen(s);
    if (n == 0 || n > MAX_RECEITA) return 0;
    for (i = 0; i < n; i++)
        if (ing_de_simbolo(s[i]) < 0) return 0;
    return 1;
}

PedidoLido *pedidos_ler(const char *caminho, size_t *n)
{
    FILE *f;
    PedidoLido *v;
    size_t cap = 1024, cont = 0, ignorados = 0;
    char l1[256], l2[256];

    *n = 0;
    f = fopen(caminho, "r");
    if (!f) {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s': %s\n",
                caminho, strerror(errno));
        return NULL;
    }
    v = malloc(cap * sizeof *v);
    if (!v) { fclose(f); fprintf(stderr, "Erro: sem memoria.\n"); return NULL; }

    while (proxima_linha(f, l1, sizeof l1)) {
        char *fim;
        long cod = strtol(l1, &fim, 10);

        if (fim == l1 || *fim != '\0') { ignorados++; continue; }   /* nao e codigo */
        if (!proxima_linha(f, l2, sizeof l2)) { ignorados++; break; } /* pedido cortado */
        if (!receita_valida(l2)) { ignorados++; continue; }

        if (cont == cap) {
            PedidoLido *novo;
            cap *= 2;
            novo = realloc(v, cap * sizeof *v);
            if (!novo) {
                free(v); fclose(f);
                fprintf(stderr, "Erro: sem memoria.\n");
                return NULL;
            }
            v = novo;
        }
        v[cont].codigo = (int)cod;
        strcpy(v[cont].receita, l2);
        cont++;
    }
    fclose(f);

    if (ignorados > 0)
        fprintf(stderr, "Aviso: %zu linha(s)/pedido(s) invalido(s) ignorado(s) em '%s'.\n",
                ignorados, caminho);
    *n = cont;
    return v;
}

/* ---------- Historico ---------- */

static int eh_inteiro(const char *s, int *out)
{
    char *fim;
    long v;
    if (*s == '\0') return 0;
    v = strtol(s, &fim, 10);
    if (*fim != '\0') return 0;
    *out = (int)v;
    return 1;
}

/* Formato "nome pontos" (o nome pode ter espacos; vale o ultimo token).
 * Aceita tambem ';' ou ',' como separador. */
static int parse_linha(const char *linha, char *nome, int *pontos)
{
    const char *p = linha + strlen(linha);
    size_t len;

    while (p > linha && !strchr(" \t;,", p[-1])) p--;
    if (p == linha) return 0;                    /* sem separador */
    if (!eh_inteiro(p, pontos)) return 0;

    len = (size_t)(p - linha);
    while (len > 0 && strchr(" \t;,", linha[len - 1])) len--;
    if (len == 0) return 0;
    if (len > MAX_NOME) len = MAX_NOME;
    memcpy(nome, linha, len);
    nome[len] = '\0';
    return 1;
}

EntradaHistorico *historico_ler(const char *caminho, size_t *n)
{
    FILE *f;
    EntradaHistorico *v;
    size_t cap = 256, cont = 0;
    char linha[256], pend[MAX_NOME + 1] = "";
    int tem_pend = 0;

    *n = 0;
    f = fopen(caminho, "r");
    if (!f) {
        if (errno == ENOENT) {               /* primeira execucao: historico vazio */
            v = malloc(sizeof *v);
            return v;                        /* NULL so se faltar memoria */
        }
        fprintf(stderr, "Erro: nao foi possivel abrir '%s': %s\n",
                caminho, strerror(errno));
        return NULL;
    }
    v = malloc(cap * sizeof *v);
    if (!v) { fclose(f); fprintf(stderr, "Erro: sem memoria.\n"); return NULL; }

    while (proxima_linha(f, linha, sizeof linha)) {
        char nome[MAX_NOME + 1];
        int pts;
        int ok = 0;

        if (parse_linha(linha, nome, &pts)) {
            ok = 1;
            tem_pend = 0;
        } else if (tem_pend && eh_inteiro(linha, &pts)) {
            /* alternativa: nome numa linha e pontuacao na seguinte */
            strcpy(nome, pend);
            ok = 1;
            tem_pend = 0;
        } else {
            strncpy(pend, linha, MAX_NOME);
            pend[MAX_NOME] = '\0';
            tem_pend = 1;
        }

        if (ok) {
            if (cont == cap) {
                EntradaHistorico *novo;
                cap *= 2;
                novo = realloc(v, cap * sizeof *v);
                if (!novo) {
                    free(v); fclose(f);
                    fprintf(stderr, "Erro: sem memoria.\n");
                    return NULL;
                }
                v = novo;
            }
            strcpy(v[cont].nome, nome);
            v[cont].pontos = pts;
            cont++;
        }
    }
    fclose(f);
    *n = cont;
    return v;
}

int historico_anexar(const char *caminho, const char *nome, int pontos)
{
    FILE *f;
    int precisa_nl = 0;

    /* Se o arquivo ja existe e nao termina em '\n', completa a linha para
     * nao colar a nova entrada na ultima. */
    f = fopen(caminho, "rb");
    if (f) {
        if (fseek(f, -1, SEEK_END) == 0) {
            int c = fgetc(f);
            if (c != EOF && c != '\n') precisa_nl = 1;
        }
        fclose(f);
    }

    f = fopen(caminho, "a");              /* append: nada anterior e perdido */
    if (!f) {
        fprintf(stderr, "Erro ao gravar '%s': %s\n", caminho, strerror(errno));
        return -1;
    }
    if (precisa_nl) fputc('\n', f);
    fprintf(f, "%s %d\n", nome, pontos);
    fclose(f);
    return 0;
}
