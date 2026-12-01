#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

void lista_inicializa(Lista *l) {
    l->primeiro = NULL;
    l->ultimo = NULL;
    l->tamanho = 0;
}

int lista_vazia(const Lista *l) {
    return l->primeiro == NULL;
}

// Insere no final: O(1) gracas ao ponteiro 'ultimo'.
int lista_insere_final(Lista *l, Pedido p) {
    CelulaLista *nova = (CelulaLista *) malloc(sizeof(CelulaLista));
    if (nova == NULL) return 0;

    nova->pedido = p;
    nova->prox = NULL;

    if (lista_vazia(l))
        l->primeiro = nova;
    else
        l->ultimo->prox = nova;

    l->ultimo = nova;
    l->tamanho++;
    return 1;
}

// Busca sequencial: O(n).
Pedido *lista_busca(const Lista *l, int id) {
    for (CelulaLista *c = l->primeiro; c != NULL; c = c->prox)
        if (c->pedido.id == id)
            return &c->pedido;
    return NULL;
}

float lista_total_faturado(const Lista *l) {
    float total = 0.0f;
    for (CelulaLista *c = l->primeiro; c != NULL; c = c->prox)
        total += c->pedido.valor;
    return total;
}

void lista_imprime(const Lista *l) {
    if (lista_vazia(l)) {
        printf("  (nenhum pedido concluido)\n");
        return;
    }
    int posicao = 1;
    for (CelulaLista *c = l->primeiro; c != NULL; c = c->prox) {
        printf("%2d.", posicao++);
        pedido_imprime(&c->pedido);
    }
}

void lista_libera(Lista *l) {
    CelulaLista *c = l->primeiro;
    while (c != NULL) {
        CelulaLista *prox = c->prox;
        free(c);
        c = prox;
    }
    l->primeiro = l->ultimo = NULL;
    l->tamanho = 0;
}
