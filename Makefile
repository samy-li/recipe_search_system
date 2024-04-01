CC = gcc
CFLAGS = -Wall -Werror -Wextra
SOURCES = main.c liste.c stats.c tests.c

compile:
	$(CC) $(SOURCES) -o main $(CFLAGS)

clean:
	rm -f main *.o
