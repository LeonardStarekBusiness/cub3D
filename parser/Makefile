NAME		= parser.a
CC		= cc
AR		= ar

CFLAGS		= -Wall -Wextra -Werror -g
ARFLAGGEN	= rcs


LIBFT		= ../libft/libft.a

SRCS		= debug.c \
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
			../libft/ft_lstsize.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(LIBFT) $(OBJS)
	$(AR) $(ARFLAGGEN) $(NAME) $(OBJEKT_DATEIEN)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
