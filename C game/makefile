CC = gcc
CFLAGS = -Wall -pedantic -ansi
OBJ = main.o PlayerMove.o map.o FloodFill.o linkedlist.o color.o terminal.o
EXEC = escape

$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

main.o : main.c PlayerMove.h map.h FloodFill.h linkedlist.h color.h terminal.h
	$(CC) $(CFLAG) -c main.c

PlayerMove.o : PlayerMove.c PlayerMove.h map.h terminal.h
	$(CC) $(CFLAG) -c PlayerMove.c

map.o : map.c map.h color.h
	$(CC) $(CFLAG) -c map.c

FloodFill.o : FloodFill.c FloodFill.h map.h
	$(CC) $(CFLAG) -c FloodFill.c

linkedlist.o : linkedlist.c linkedlist.h
	$(CC) $(CFLAG) -c linkedlist.c

color.o : color.c color.h
	$(CC) $(CFLAG) -c color.c

terminal.o : terminal.c terminal.h
	$(CC) $(CFLAGS) -c terminal.c

clean:
	rm -f $(EXEC) $(OBJ)

