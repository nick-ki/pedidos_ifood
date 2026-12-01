#ifndef PEDIDO_H
#define PEDIDO_H

#include <stddef.h>

#define TAM_NOME  50
#define TAM_ITENS 256

//Registro que representa um pedido do restaurante
typedef struct {
    int   id;
    char  cliente[TAM_NOME];
    char  itens[TAM_ITENS];
    float valor;
    char  cep[9];     //8digitos
} Pedido;

void pedido_imprime(const Pedido *p);
void formata_reais(float valor, char *dest, size_t tam);   // 19.99 -> "19,99"

#endif
