CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
SOURCES = main.c liste.c stats.c tests.c
EXEC = main



all:link

compile: main.o liste.o stats.o tests.o

main.o: main.c
	$(CC) -c $<

liste.o:liste.c liste.h
	$(CC) -c $<
tests.o: tests.c tests.h
	$(CC) -c $<

link: compile
	$(CC) $(patsubst %.c, %.o, $(SOURCES)) -o $(EXEC)
clean:
	rm -f $(EXEC) *.o
