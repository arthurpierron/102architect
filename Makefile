##
## EPITECH PROJECT, 2024
## makefile
## File description:
## makefile
##

SRC = architect.c \
      flag_r_s.c \
	  find_error.c \

OBJ = $(SRC:.c=.o)

NAME = 102architect

all:    $(NAME)

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ) -lm -g

clean:
	rm -f *.o

fclean: clean
	rm -f 102architect

re:	fclean all
