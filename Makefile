NAME = cub3D
LIBNAME = libft/libft.a arena/arena.a datastructures/datastructures.a \
		math/complex_math.a graphics/graphics.a parser/parser.a

CFLAGGEN = -Wall -Wextra -Werror -g 

CC = cc

QUELLE_DATEIEN = tester.c

OBJEKT_DATEIEN = $(QUELLE_DATEIEN:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGGEN) -c $< -o $@

libs:
	cd libft && make
	cd math && make
	cd datastructures && make
	cd arena && make
	cd graphics && make
	cd parser && make

$(NAME): $(OBJEKT_DATEIEN) libs
	$(CC) $(CFLAGGEN) $(OBJEKT_DATEIEN) $(LIBNAME) -lmlx -lXext -lX11 -o $(NAME) -lm

clean: 
	rm -f $(OBJEKT_DATEIEN)
	rm -f $(SUPRESSION_FILE)
	cd libft && make clean
	cd math && make clean
	cd datastructures && make clean
	cd arena && make clean
	cd graphics && make clean
	cd parser && make clean

fclean: clean 
	rm -f $(NAME)
	rm -f $(LIBNAME)

re: fclean all

.PHONY: all clean flcean re
