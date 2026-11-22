#ifndef AVL_H
#define AVL_H

typedef struct str_NodoAvl NodoAvl;

NodoAvl*    avlInserirPedido(NodoAvl *raiz, int cod, const char *receita);
const char* avlBuscarReceita(NodoAvl *raiz, int cod);
int         avlAltura(const NodoAvl *no);   /* NULL = -1, folha = 0 */
int         avlMenorCod(const NodoAvl *raiz);
int         avlMaiorCod(const NodoAvl *raiz);
NodoAvl*    avlDestruir(NodoAvl *raiz);

#endif