CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99

all:
	$(CC) $(CFLAGS) custom_allocator.c -o allocator

run:
	./allocator