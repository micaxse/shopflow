CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
SRC = main.c utils.c produit.c client.c commande.c statistique.c initialisation.c
OBJ = $(SRC:.c=.o)
EXEC = shopflow

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJ) $(EXEC)

.PHONY: all clean
