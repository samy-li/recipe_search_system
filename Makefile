CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
SOURCES = main.c liste.c stats.c tests.c
EXEC = main



all:link

compile: main.o liste.o stats.o tests.o

main.o: main.c
	$(CC) -c $< $(CFLAGS)

liste.o:liste.c liste.h
	$(CC) -c $< $(CFLAGS)
	
stats.o: stats.c stats.h
	$(CC) -c <$ $(CFLAGS)
tests.o: tests.c tests.h
	$(CC) -c $< $(CFLAGS)


link: compile
	$(CC) $(patsubst %.c, %.o, $(SOURCES)) -o $(EXEC)
clean:
	rm -f $(EXEC) *.o
