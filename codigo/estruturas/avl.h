#ifndef AVL_H
#define AVL_H

typedef struct str_NodoAvl NodoAvl;

NodoAvl*    avlInserirPedido(NodoAvl *raiz, int cod, const char *receita);
char* avlBuscarReceita(NodoAvl *raiz, int cod);
int         avlMenorCod(const NodoAvl *raiz);
int         avlMaiorCod(const NodoAvl *raiz);

void        avlAtualizarAltura(NodoAvl *no);
int         avlAltura(const NodoAvl *no);   /* NULL = -1, folha = 0 */
int         avlFb(const NodoAvl *no);       /* fator de balanceamento */
NodoAvl*    avlDestruir(NodoAvl *raiz);
NodoAvl*    avlRemover(NodoAvl *raiz, int cod);
NodoAvl*    avlBuscar(NodoAvl *raiz, int cod);
NodoAvl*    avlReequilibrar(NodoAvl *raiz);
NodoAvl     avlInserir(NodoAvl *raiz, Produto p);
NodoAvl*    avlMinimo(NodoAvl *raiz);
NodoAvl*    avlMaximo(NodoAvl *raiz);
NodoAvl*    avlRotDir(NodoAvl *y);
NodoAvl*    avlRotEsq(NodoAvl *x);

#endif