#include "arena.h"

void	arena_free(void *ptr)
{
	static _Bool	initialised;
	t_block			*block;
	static t_arena	*arena;

	if (!initialised)
	{
		arena = arena_destroy();
		initialised = 1;
		return ;
	}
	if (!ptr)
		return ;
	block = ptr - sizeof(t_block);
	if (block->prev < arena->memory && block->prev)
		write(2, "Invalid pointer!", 16);
	else
		block->freed = 1;
}

void	*first_fit(t_arena *arena, size_t n)
{
	t_block	*block;

	if (!arena->inc || !((arena->inc - INIT_SIZE) % ADD_SIZE))
		return (NULL);
	block = (void *)arena->memory;
	if (arena->blocks_added > 0)
		block = (void *)(arena->add_blocks[arena->blocks_added - 1]);
	while (block->next)
	{
		if (block->freed && block->size >= n)
			return (block);
		block = block->next;
	}
	return (NULL);
}

static void	*arena_malloc_init(_Bool *init)
{
	t_arena	*arena;

	arena = malloc(sizeof(t_arena));
	arena->memory = malloc(INIT_SIZE);
	arena->blocks_added = 0;
	arena->add_blocks = ft_calloc(sizeof(void *), (MAX_SIZE / ADD_SIZE));
	if (!(arena->memory))
		exit(1);
	arena->inc = 0;
	*init = 1;
	return (arena);
}

static void	*new_blk(t_arena *arena, size_t n, void **prev_addr)
{
	t_block			mem_block;
	void			*block_addr;
	size_t			i;
	size_t			block;

	if ((arena->inc + n + sizeof(t_block)) < INIT_SIZE)
		block_addr = arena->memory + arena->inc;
	else
	{
		i = (arena->inc) - INIT_SIZE;
		block = (i / ADD_SIZE) - 1;
		block_addr = (arena->add_blocks)[block] + (i % ADD_SIZE);
	}
	mem_block.size = n;
	mem_block.freed = 0;
	mem_block.next = block_addr + sizeof(t_block) + n;
	if ((mem_block.next + sizeof(t_block)) >= (arena->memory + INIT_SIZE))
		mem_block.next = NULL;
	mem_block.prev = *prev_addr;
	*prev_addr = block_addr;
	if (mem_block.next)
		((t_block *)(mem_block.next))->next = NULL;
	ft_memcpy(block_addr, &mem_block, sizeof(mem_block));
	arena->inc += sizeof(t_block) + n;
	return (block_addr);
}

_Bool	arena_new_add_block(t_arena *arena, size_t n)
{
	if ((n + sizeof(t_block)) > ADD_SIZE)
		return (0);
	arena->add_blocks[arena->blocks_added] = malloc(ADD_SIZE);
	if (!arena->add_blocks[arena->blocks_added])
		terminate("Malloc fail!");
	arena->blocks_added++;
	arena->inc = INIT_SIZE + (ADD_SIZE * arena->blocks_added);
	return (1);
}

//Shall be called after arena_init().
void	*arena_malloc(size_t n)
{
	static _Bool	initialised;
	static t_arena	*arena;
	static void		*prev_addr;
	void			*tmp_addr;

	if (!initialised)
		return (arena = arena_malloc_init(&initialised));
	if (!n || (n + sizeof(t_block)) > MAX_SIZE)
		return (NULL);
	tmp_addr = first_fit(arena, n);
	if ((arena->inc + n + sizeof(t_block))
		> (INIT_SIZE + (arena->blocks_added * ADD_SIZE)))
	{
		if (!arena_new_add_block(arena, n))
			return (NULL);
	}
	else if ((n + sizeof(t_block)) > INIT_SIZE)
		return (NULL);
	if (arena->inc > MAX_SIZE)
		terminate("out of memory!");
	if (tmp_addr)
	{
		((t_block *)tmp_addr)->freed = 0;
		return (sizeof(t_block) + tmp_addr);
	}
	else
		return (sizeof(t_block) + new_blk(arena, n, &prev_addr));
}

//Shall be called after arena_init()
void	*arena_destroy(void)
{
	static _Bool	initialised;
	static t_arena	*arena;
	size_t			i;
	size_t			n;

	if (!initialised)
	{
		arena = arena_malloc(0);
		initialised = 1;
		return (arena);
	}
	i = 0;
	n = MAX_SIZE / ADD_SIZE;
	while (i < n)
	{
		free((arena->add_blocks)[i]);
		i++;
	}
	free(arena->add_blocks);
	free(arena->memory);
	free(arena);
	return (NULL);
}

//The first call initialises the arena and makes
//arena_init() and arena_free() usable.
//Using them before is undefined behavior.
void	arena_init(void)
{
	arena_free(NULL);
}

_Noreturn void	terminate(char *msg)
{
	arena_destroy();
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	exit(1);
}

char	*heapstr(char *content)
{
	char	*hstr;
	size_t	l;

	l = ft_strlen(content);
	hstr = arena_malloc(l + 1);
	ft_memcpy(hstr, content, l);
	hstr[l] = 0;
	return (hstr);
}
