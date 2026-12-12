NAME = graphics.a

CFLAGGEN = -Wall -Wextra -Werror -g
ARFLAGGEN = rcs

CC = cc
AR = ar

QUELLE_DATEIEN = graphics.c ../math/quake_sqrt.c ../math/complex_arithmetic.c ../math/trig.c ../math/complex_compare.c ../math/rounding.c

OBJEKT_DATEIEN = $(QUELLE_DATEIEN:.c=.o)


all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGGEN) -c $< -o $@

$(NAME): $(OBJEKT_DATEIEN)
	$(AR) $(ARFLAGGEN) $(NAME) $(OBJEKT_DATEIEN) -lm

clean: 
	rm -f $(OBJEKT_DATEIEN)

fclean: clean 
	rm -f $(NAME)

re: fclean all

.PHONY: all clean flcean re
