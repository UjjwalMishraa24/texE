CC = clang
texe: texe.c
	$(CC) texe.c -o texe -Wall -Wextra -pedantic -std=c99
