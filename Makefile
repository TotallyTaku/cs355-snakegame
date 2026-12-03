CC = gcc
CFLAGS = -Wall -Wextra -g 
LDLIBS = -lncursesw 


ifdef ASCII
	CFLAGS += -DASCII 
endif

OBJS = game.o snake.o apple.o 

game: $(OBJS) 
	$(CC) $(CFLAGS) -o game $(OBJS) $(LDLIBS)

game.o: game.c point.h snake.h apple.h 
snake.o: snake.c point.h snake.h 
apple.o: apple.c point.h snake.h apple.h 

run: game 
	./game 

large: game
	./game large 

classic: game
	./game classic


clean: 
	rm -f game $(OBJS)

.PHONY: run large clean classic 
