game: game.c 
	gcc game.c -l ncurses -o game
	./game 
	rm game 

clean: 
	rm  game
