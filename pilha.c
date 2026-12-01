#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

void pilha_inicializa(Pilha *p) {
    p->topo = NULL;
    p->tamanho = 0;
}

int pilha_vazia(const Pilha *p) {
    return p->topo == NULL;
}

int pilha_empilha(Pilha *p, Pedido ped) {
    CelulaPilha *nova = (CelulaPilha *) malloc(sizeof(CelulaPilha));
    if (nova == NULL) return 0;

    nova->pedido = ped;
    nova->abaixo = p->topo;
    p->topo = nova;
    p->tamanho++;
    return 1;
}

int pilha_desempilha(Pilha *p, Pedido *saida) {
    if (pilha_vazia(p)) return 0;

    CelulaPilha *aux = p->topo;
    *saida = aux->pedido;
    p->topo = aux->abaixo;
    free(aux);
    p->tamanho--;
    return 1;
}

void pilha_imprime(const Pilha *p) {
    if (pilha_vazia(p)) {
        printf("  (nenhum cancelamento)\n");
        return;
    }
    int posicao = 1;
    for (CelulaPilha *c = p->topo; c != NULL; c = c->abaixo) {
        printf("%2d.", posicao++);
        pedido_imprime(&c->pedido);
    }
}

void pilha_libera(Pilha *p) {
    Pedido descarte;
    while (pilha_desempilha(p, &descarte))
        ;
}
