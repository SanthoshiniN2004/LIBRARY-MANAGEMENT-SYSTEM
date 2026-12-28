CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c utils.c books.c issues.c files.c

lms: $(SRC) lms.h
	$(CC) $(CFLAGS) $(SRC) -o lms

clean:
	rm -f lms lms.exe
