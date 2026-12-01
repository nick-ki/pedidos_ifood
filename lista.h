#ifndef LISTA_H
#define LISTA_H

#include "pedido.h"

//LISTA encadeada simples: pedidos concluidos, na ordem de conclusao
typedef struct CelulaLista {
    Pedido pedido;
    struct CelulaLista *prox;
} CelulaLista;

typedef struct {
    CelulaLista *primeiro;
    CelulaLista *ultimo;
    int tamanho;
} Lista;

void   lista_inicializa(Lista *l);
int    lista_vazia(const Lista *l);
int    lista_insere_final(Lista *l, Pedido p);
Pedido *lista_busca(const Lista *l, int id);   //null se ñ achar
float  lista_total_faturado(const Lista *l);
void   lista_imprime(const Lista *l);
void   lista_libera(Lista *l);

#endif
