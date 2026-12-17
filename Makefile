##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the mraio program
##

SRC	=	dev/save_pos.c \
		parsing/data_parsing.c \
		parsing/get_position_in_tileset.c \
		parsing/get_data_enemy.c \
		parsing/get_data_object.c \
		parsing/tiles_parsing.c \
		parsing/enemies_parsing.c \
		init/init.c \
		src/view_handler.c \
		tiles/tiles_animations.c \
		tiles/tiles_handler.c \
		enemies/enemies_handler.c \
		objects/objects_handler.c \
		character/block_interactions.c \
		character/character_animations.c \
		character/character_collisions.c \
		character/character_movement.c \
		character/character_handler.c \
		src/close_game.c \
		src/main.c

OBJ	=	$(SRC:.c=.o)

NAME	=	mraio

all:	$(NAME)

$(NAME):	$(OBJ)
	clang -o $(NAME) $(OBJ) -Iinclude/ -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -Wall -Wextra

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
