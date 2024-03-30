CC = gcc
CFLAGS = -Wall -Werror -Wextra
SOURCES = main.c liste.c stats.c tests.c

compile:
	$(CC) $(SOURCES) -o main $(CFLAFS)

clean: compile
	rm -f main *.o
