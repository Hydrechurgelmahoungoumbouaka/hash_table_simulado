all:
	gcc -o prog *.c -g -Wall -Werror -Wextra && valgrind ./prog
