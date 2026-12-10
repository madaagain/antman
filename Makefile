##
## EPITECH PROJECT, 2026
## antman
## File description:
## Builds the shared library, antman and giantman
##

DIRS	=	lib/itsy antman giantman

all:
	@for dir in $(DIRS); do $(MAKE) -C $$dir || exit 1; done

clean:
	@for dir in $(DIRS); do $(MAKE) -C $$dir clean; done

fclean:
	@for dir in $(DIRS); do $(MAKE) -C $$dir fclean; done

re:	fclean all

.PHONY:	all clean fclean re
