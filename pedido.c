#include <stdio.h>
#include "pedido.h"

//escreve o valor com 2 casas e virgula decimal, como no Brasil (19.99 -> "19,99")
void formata_reais(float valor, char *dest, size_t tam) {
    snprintf(dest, tam, "%.2f", valor);
    for (char *c = dest; *c != '\0'; c++)
        if (*c == '.') *c = ',';
}

void pedido_imprime(const Pedido *p) {
    char valor[24];
    formata_reais(p->valor, valor, sizeof valor);
    printf("  #%03d | %-20s | R$ %8s\n", p->id, p->cliente, valor);
    printf("        Itens: %s\n", p->itens);
    if (p->cep[0] != '\0')
        printf("        CEP: %s\n", p->cep);
}
