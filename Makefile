##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the mraio program
##

SRC	=	dev/save_pos.c \
		parsing/get_position_in_tileset.c \
		parsing/level_parsing.c \
		init/init.c \
		src/view_handler.c \
		character/character.c \
		src/close_game.c \
		src/main.c

OBJ	=	$(SRC:.c=.o)

NAME	=	mraio

all:	$(NAME)

$(NAME):	$(OBJ)
	clang -o $(NAME) $(OBJ) -Iinclude/ -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
