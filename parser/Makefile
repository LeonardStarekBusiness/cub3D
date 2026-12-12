NAME = parser.a

CFLAGGEN = -Wall -Wextra -Werror
ARFLAGGEN = rcs

CC = cc
AR = ar

QUELLE_DATEIEN = debug.c \
			free.c \
			line.c \
			read_file.c \
			ident.c \
			color.c \
			apply.c \
			map_build.c \
			map_check.c \
			parse.c \
			../libft/ft_lstadd_back.c \
			../libft/ft_lstadd_front.c \
			../libft/ft_lstclear.c \
			../libft/ft_lstdelone.c \
			../libft/ft_lstiter.c \
			../libft/ft_lstlast.c \
			../libft/ft_lstmap.c \
			../libft/ft_lstnew.c \
			../libft/ft_lstsize.c \
			../libft/ft_isdigit.c \
			../libft/ft_substr.c \
			../libft/ft_strncmp.c \
			../libft/ft_putendl_fd.c \
			../libft/ft_putstr_fd.c \
			../libft/ft_putnbr_fd.c \
			../libft/ft_putchar_fd.c \
			../libft/ft_strdup.c \
			../libft/get_next_line_bonus.c \
			../libft/get_next_line_utils_bonus.c 

OBJEKT_DATEIEN = $(QUELLE_DATEIEN:.c=.o)


all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGGEN) -c $< -o $@

$(NAME): $(OBJEKT_DATEIEN)
	$(AR) $(ARFLAGGEN) $(NAME) $(OBJEKT_DATEIEN)

clean: 
	rm -f $(OBJEKT_DATEIEN)

fclean: clean 
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
