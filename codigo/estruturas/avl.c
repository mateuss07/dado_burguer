/* ============================================================
   Estrutura do nó: igual ao NodoArv da Abp, mas com 'altura'.
   ============================================================ */
#include <stdlib.h>
#include <string.h>
#include "ponte.h"
#include "avl.h"
#include "metricas.h"
 
typedef struct {
    int   cod;
    char  nome[50];     /* aqui fica a receita */
    float preco;        /* não usado */
} Produto;


struct str_NodoAvl {
    Produto  dado;
    NodoAvl *esq;
    NodoAvl *dir;
    int      altura;   /* folha = 0; NULL = -1 (por convenção) */
};

/* Retorna -1 para NULL (convenção: folha=0, NULL=-1).
   Necessário para que 1 + max(h_esq, h_dir) funcione corretamente. */
int avlAltura(const NodoAvl *no) {
    if (no == NULL) return -1;
    return no->altura;
}

/* FB = h(esq) - h(dir). Positivo = pesado à esq; negativo = pesado à dir. */
int avlFb(const NodoAvl *no) {
    if (no == NULL) return 0;
    return avlAltura(no->esq) - avlAltura(no->dir);
}

/* Recalcula e armazena a altura de 'no' com base nas alturas dos filhos.
   Chamado sempre que um filho muda (inserção, remoção ou rotação). */
void avlAtualizarAltura(NodoAvl *no) {
    int ae = avlAltura(no->esq);
    int ad = avlAltura(no->dir);
    if (ae > ad)
        no->altura = 1 + ae;
    else
        no->altura = 1 + ad;
}

/* Rotação simples à DIREITA (caso LL).
   x sobe; B (filho dir de x) passa para filho esq de y.
   Atualiza y primeiro (ficou abaixo), depois x. */
NodoAvl* avlRotDir(NodoAvl *y) {
    NodoAvl *x = y->esq;
    NodoAvl *B = x->dir;
    x->dir = y;
    y->esq = B;
    avlAtualizarAltura(y);
    avlAtualizarAltura(x);
    g_met.avl_rotacoes++;
    return x;
}

/* Rotação simples à ESQUERDA (caso RR). Simétrica à anterior.
   y sobe; B (filho esq de y) passa para filho dir de x. */
NodoAvl* avlRotEsq(NodoAvl *x) {
    NodoAvl *y = x->dir;
    NodoAvl *B = y->esq;
    y->esq = x;
    x->dir = B;
    avlAtualizarAltura(x);
    avlAtualizarAltura(y);
    g_met.avl_rotacoes++;
    return y;
}

/* Verifica o FB e aplica a rotação correta.
   Usada tanto na inserção quanto na remoção. */
NodoAvl* avlReequilibrar(NodoAvl *raiz) {
    avlAtualizarAltura(raiz);
    int fb = avlFb(raiz);

    /* LL: pesado à esq, filho esq também pesado à esq ou equilibrado */
    if (fb == +2 && avlFb(raiz->esq) >= 0)
        return avlRotDir(raiz);

    /* RR: pesado à dir, filho dir também pesado à dir ou equilibrado */
    if (fb == -2 && avlFb(raiz->dir) <= 0)
        return avlRotEsq(raiz);

    /* LR: pesado à esq, filho esq pesado à dir → transforma LR em LL */
    if (fb == +2 && avlFb(raiz->esq) < 0) {
        raiz->esq = avlRotEsq(raiz->esq);
        return avlRotDir(raiz);
    }

    /* RL: pesado à dir, filho dir pesado à esq → transforma RL em RR */
    if (fb == -2 && avlFb(raiz->dir) > 0) {
        raiz->dir = avlRotDir(raiz->dir);
        return avlRotEsq(raiz);
    }

    return raiz;   /* sem desequilíbrio */
}

/* Busca: idêntica à Abp — a altura garantida torna-a O(log n). */
NodoAvl* avlBuscar(NodoAvl *raiz, int cod) {
    if (raiz == NULL)           return NULL;
    g_met.avl_comparacoes++;
    if (cod == raiz->dado.cod) return raiz;
    if (cod < raiz->dado.cod)  return avlBuscar(raiz->esq, cod);
    return avlBuscar(raiz->dir, cod);
}

/* Inserção: descida igual à Abp; na subida, reequilibra cada ancestral.
   No máximo uma rotação por inserção.
   Uso: raiz = avlInserir(raiz, produto); */
NodoAvl* avlInserir(NodoAvl *raiz, Produto valor) {
    if (raiz == NULL) {
        NodoAvl *novo = (NodoAvl*) malloc(sizeof(NodoAvl));
        novo->dado   = valor;
        novo->esq    = NULL;
        novo->dir    = NULL;
        novo->altura = 0;
        g_met.avl_nos++;
        return novo;
    }
    if (valor.cod < raiz->dado.cod)
        raiz->esq = avlInserir(raiz->esq, valor);
    else if (valor.cod > raiz->dado.cod)
        raiz->dir = avlInserir(raiz->dir, valor);
    else
        return raiz;   /* duplicado: ignora */
    return avlReequilibrar(raiz);
}

/* Auxiliar: menor nó da subárvore (sucessor em-ordem). */
NodoAvl* avlMinimo(NodoAvl *raiz) {
    while (raiz->esq != NULL) raiz = raiz->esq;
    return raiz;
}

/* Remoção: mesmos três casos da Abp; na subida, reequilibra cada ancestral.
   Podem ser necessárias múltiplas rotações (uma por nível desequilibrado).
   Uso: raiz = avlRemover(raiz, cod); */
NodoAvl* avlRemover(NodoAvl *raiz, int cod) {
    if (raiz == NULL) return NULL;

    if (cod < raiz->dado.cod) {
        raiz->esq = avlRemover(raiz->esq, cod);
    } else if (cod > raiz->dado.cod) {
        raiz->dir = avlRemover(raiz->dir, cod);
    } else {
        if (raiz->esq == NULL) {
            NodoAvl *filho = raiz->dir; free(raiz); return filho;
        }
        if (raiz->dir == NULL) {
            NodoAvl *filho = raiz->esq; free(raiz); return filho;
        }
        /* dois filhos: substitui pelo sucessor em-ordem */
        NodoAvl *sucessor = avlMinimo(raiz->dir);
        raiz->dado = sucessor->dado;
        raiz->dir  = avlRemover(raiz->dir, sucessor->dado.cod);
    }
    return avlReequilibrar(raiz);
}

/* Destroi toda a árvore em pós-ordem.
   Uso: raiz = avlDestruir(raiz); */
NodoAvl* avlDestruir(NodoAvl *raiz) {
    if (raiz == NULL) return NULL;
    raiz->esq = avlDestruir(raiz->esq);
    raiz->dir = avlDestruir(raiz->dir);
    free(raiz);
    return NULL;
}

//OUTRAS FUNÇÕES, DIRETAMENTE PRO JOGO:

NodoAvl* avlInserirPedido(NodoAvl *raiz, int cod, const char *receita) {
    Produto p;
    p.cod = cod;
    strncpy(p.nome, receita, sizeof(p.nome) - 1);
    p.nome[sizeof(p.nome) - 1] = '\0';
    p.preco = 0;
    return avlInserir(raiz, p);
}

/* Busca o pedido e devolve a receita (ou NULL se não existir).
   Conta 1 busca; as comparações são contadas dentro de avlBuscar. */
 char* avlBuscarReceita(NodoAvl *raiz, int cod) {
    NodoAvl *no;
    g_met.avl_buscas++;
    no = avlBuscar(raiz, cod);
    if (no == NULL) return NULL;
    return no->dado.nome;
}

/* Menor código da árvore (árvore não vazia). */
int avlMenorCod(const NodoAvl *raiz) {
    while (raiz->esq != NULL) raiz = raiz->esq;
    return raiz->dado.cod;
}

/* Maior código da árvore (árvore não vazia). */
int avlMaiorCod(const NodoAvl *raiz) {
    while (raiz->dir != NULL) raiz = raiz->dir;
    return raiz->dado.cod;
}