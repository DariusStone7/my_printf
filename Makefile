TARGET = my_printf

SRC = my_printf.c

OBJ = my_printf.o

CFLAGS = -Wall -Wextra -Werror

all: $(TARGET) 

$(TARGET): $(OBJ) 
	gcc $(CFLAGS) -o $(TARGET) $(SRC) 

$(OBJ): $(SRC) 
	gcc $(CFLAGS) -c $(SRC) 

clean: 
	rm -f *.o 

fclean: clean 
	rm -f $(TARGET) 

re: fclean all