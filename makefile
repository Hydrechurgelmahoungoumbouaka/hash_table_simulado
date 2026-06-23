all:
	gcc -o prog *.c -g -Wall -Werror -Wextra
vazamento:
	valgrind ./prog
clea:
	rm *.o