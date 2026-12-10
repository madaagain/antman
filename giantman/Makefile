##
## EPITECH PROJECT, 2026
## antman
## File description:
## Builds the giantman binary
##

SRC	=	src/main.c

OBJ	=	$(SRC:.c=.o)

NAME	=	giantman

LIB_DIR	=	../lib/itsy

LIB	=	$(LIB_DIR)/libitsy.a

CFLAGS	=	-Wall -Wextra -O2 -fno-builtin

CPPFLAGS	=	-I../include

LDFLAGS	=	-L$(LIB_DIR) -litsy

all:	library $(NAME)

library:
	$(MAKE) -C $(LIB_DIR)

$(NAME):	$(OBJ) $(LIB)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS)

clean:
	$(RM) $(OBJ)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all library clean fclean re
