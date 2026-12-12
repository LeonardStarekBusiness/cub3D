#ifndef ARENA_H
# define ARENA_H
# include "../libft/libft.h"
# ifndef INIT_SIZE
#  define INIT_SIZE 131072
# endif
# ifndef ADD_SIZE
#  define ADD_SIZE 65536
# endif
# ifndef MAX_SIZE
#  define MAX_SIZE 16777216
# endif

typedef struct s_arena
{
	void		*memory;
	size_t		inc;
	void		**add_blocks;
	size_t		blocks_added;
}				t_arena;

typedef struct s_block
{
	size_t		size;
	void		*next;
	_Bool		freed;
	void		*prev;
}				t_block;

void	arena_init(void);
void	*arena_malloc(size_t n);
void	terminate(char *msg);
void	*arena_destroy(void);
void	arena_free(void *ptr);
char	*heapstr(char *content);

#endif //ARENA_H
