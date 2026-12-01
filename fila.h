#ifndef FILA_H
#define FILA_H

#include "pedido.h"

typedef struct CelulaFila {
    Pedido pedido;
    struct CelulaFila *prox;
} CelulaFila;

typedef struct {
    CelulaFila *inicio;
    CelulaFila *fim;
    int tamanho;
} Fila;

void fila_inicializa(Fila *f);
int  fila_vazia(const Fila *f);
int  fila_enfileira(Fila *f, Pedido p);
int  fila_desenfileira(Fila *f, Pedido *saida);
int  fila_remove_por_id(Fila *f, int id, Pedido *removido);
void fila_imprime(const Fila *f);
void fila_libera(Fila *f);

#endif
