#ifndef PILHA_H
#define PILHA_H

#include "pedido.h"

typedef struct CelulaPilha {
    Pedido pedido;
    struct CelulaPilha *abaixo;
} CelulaPilha;

typedef struct {
    CelulaPilha *topo;
    int tamanho;
} Pilha;

void pilha_inicializa(Pilha *p);
int  pilha_vazia(const Pilha *p);
int  pilha_empilha(Pilha *p, Pedido ped);
int  pilha_desempilha(Pilha *p, Pedido *saida);
void pilha_imprime(const Pilha *p);
void pilha_libera(Pilha *p);

#endif
