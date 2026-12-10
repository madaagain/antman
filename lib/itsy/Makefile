##
## EPITECH PROJECT, 2026
## antman
## File description:
## Builds the itsy compression library shared by both binaries
##

SRC	=	apm.c	\
		buffer.c	\
		cli.c	\
		coder.c	\
		compress.c	\
		decompress.c	\
		engine.c	\
		engine_bit.c	\
		file_io.c	\
		hash.c	\
		image_model.c	\
		image_neighbors.c	\
		logistic.c	\
		match.c	\
		match_predict.c	\
		memory.c	\
		mixer.c	\
		p3_codec.c	\
		p3_parser.c	\
		p3_tokenizer.c	\
		primer.c	\
		residuals.c	\
		separator_model.c	\
		separators.c	\
		session.c	\
		streams.c	\
		table.c	\
		text_model.c	\
		varint.c

OBJ	=	$(SRC:.c=.o)

NAME	=	libitsy.a

CFLAGS	=	-Wall -Wextra -O2 -fno-builtin

CPPFLAGS	=	-I../../include

all:	$(NAME)

$(NAME):	$(OBJ)
	$(AR) rc $(NAME) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
