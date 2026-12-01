CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJ = main.o pedido.o fila.o lista.o pilha.o

pedidos: $(OBJ)
	$(CC) $(CFLAGS) -o pedidos $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJ) pedidos
