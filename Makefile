CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
SOURCES = main.c liste.c stats.c
TEST_SRCS = tests.c liste.c stats.c
EXEC = main
TEST_EXE = test 


all:link

compile: main.o liste.o stats.o

main.o: main.c
	$(CC) -c $< $(CFLAGS)

liste.o:liste.c liste.h
	$(CC) -c $< $(CFLAGS)
	
stats.o: stats.c stats.h
	$(CC) -c $< $(CFLAGS)
$(TEST_EXE): $(TEST_SRCS)
	$(CC) -o $(TEST_EXE)  $^ $(CFLAGS) -lcunit


link: compile
	$(CC) $(patsubst %.c, %.o, $(SOURCES)) -o $(EXEC)

html:README.md
	pandoc -o README.html $<

clean:
	rm -f $(EXEC) $(TEST_EXE) *.out  *.o
