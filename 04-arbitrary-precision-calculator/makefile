SRC = main.c insert.c convert.c print_list.c addition.c subtraction.c multiplication.c division.c
OBJ = $(SRC:.c=.o)

apc: $(OBJ)
	gcc -o apc $(OBJ)

%.o: %.c apc.h
	gcc -c $< -o $@

clean:
	del /Q *.o apc.exe 2>NUL
	del /Q apc 2>NUL