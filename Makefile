NAME = cub3D
LIBNAME = libft/libft.a

CFLAGGEN = -Wall -Wextra -Werror -g 

CC = cc

QUELLE_DATEIEN = tester.c \
				 arena/arena.c \
				 datastructures/linkedlist.c datastructures/hashtable.c datastructures/stack.c \
				 graphics/graphics.c \
				 math/complex_arithmetic.c math/complex_compare.c math/quake_sqrt.c math/rotations.c \
				 	math/rounding.c math/trig.c math/vector_arithmetic.c math/vector_scaling.c math/ft_atan2.c\
				parser/debug.c parser/free.c parser/line.c parser/read_file.c parser/ident.c parser/color.c \
					parser/apply.c parser/map_build.c parser/map_check.c parser/parse.c

OBJEKT_DATEIEN = $(QUELLE_DATEIEN:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGGEN) -c $< -o $@

libs:
	cd libft && make

$(NAME): $(OBJEKT_DATEIEN) libs
	$(CC) $(CFLAGGEN) $(OBJEKT_DATEIEN) $(LIBNAME) -lmlx -lXext -lX11 -o $(NAME) -lm

clean: 
	rm -f $(OBJEKT_DATEIEN)
	rm -f $(SUPRESSION_FILE)
	cd libft && make clean

fclean: clean 
	rm -f $(NAME)
	rm -f $(LIBNAME)

re: fclean all

.PHONY: all clean flcean re
