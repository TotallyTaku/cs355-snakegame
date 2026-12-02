CC = gcc
CFLAGS = -Wall -Wextra -g 
LDLIBS = -lncurses 

game: game.c 
	$(CC) $(CFLAGS) -o game game.c $(LDLIBS)

run: game
	./game 

large: game
	./game large 

clean: 
	rm -f game

.PHONY: run large clean
