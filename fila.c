#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

void fila_inicializa(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

int fila_vazia(const Fila *f) {
    return f->inicio == NULL;
}

// Insere no FIM da fila: O(1) porque guardamos o ponteiro 'fim'.
int fila_enfileira(Fila *f, Pedido p) {
    CelulaFila *nova = (CelulaFila *) malloc(sizeof(CelulaFila));
    if (nova == NULL) return 0;

    nova->pedido = p;
    nova->prox = NULL;

    if (fila_vazia(f))
        f->inicio = nova;
    else
        f->fim->prox = nova;

    f->fim = nova;
    f->tamanho++;
    return 1;
}

// Remove do INICIO da fila: O(1).
int fila_desenfileira(Fila *f, Pedido *saida) {
    if (fila_vazia(f)) return 0;

    CelulaFila *aux = f->inicio;
    *saida = aux->pedido;
    f->inicio = aux->prox;

    if (f->inicio == NULL)   // a fila ficou vazia: 'fim' nao pode apontar para lixo
        f->fim = NULL;

    free(aux);
    f->tamanho--;
    return 1;
}

int fila_remove_por_id(Fila *f, int id, Pedido *removido) {
    CelulaFila *anterior = NULL;
    CelulaFila *atual = f->inicio;

    while (atual != NULL && atual->pedido.id != id) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) return 0;

    *removido = atual->pedido;

    if (anterior == NULL)
        f->inicio = atual->prox;
    else
        anterior->prox = atual->prox;

    if (atual == f->fim)
        f->fim = anterior;

    free(atual);
    f->tamanho--;
    return 1;
}

void fila_imprime(const Fila *f) {
    if (fila_vazia(f)) {
        printf("  (nenhum pedido aguardando)\n");
        return;
    }
    int posicao = 1;
    for (CelulaFila *c = f->inicio; c != NULL; c = c->prox) {
        printf("%2d.", posicao++);
        pedido_imprime(&c->pedido);
    }
}

void fila_libera(Fila *f) {
    Pedido descarte;
    while (fila_desenfileira(f, &descarte))
        ;
}
