#include "cub3D.h"
#include "math/complex_math.h"
#include "math.h"

int main(int ac, char **av)
{
	//ARENA
	arena_init();
/*
	//MATH
	t_vec2 vector = {{1,0}};
	vector.complex = c_rotate(vector.complex, 45);
	print_complex(vector.complex);
	vector.vector = vec_add(vector.vector, vector.vector);
	print_complex(vector.complex);
	printf("%f\n", fast_sqrt(9));
	printf("%f, %f\n", ft_floor(420.5), ft_ceil(420.5)); 
	
	//STACK
	t_stack stack1 = stack();
	printf("%d, %d\n", stack1.size, stack1.max_size);
	for (int i = 42; i < 100; i++)
		push(&stack1, i);
	while (!isempty(stack1))
		printf("popped %d\n", pop(&stack1));
	//del(&stack1); 

	//HASHTABLE
	t_hashtable *tisch = new_hashtable(10);
	hash_insert(tisch, 1, heapstr("funny"));
	hash_insert(tisch, 1, heapstr("unfunny"));
	hash_insert(tisch, 11, heapstr("DER TOODE NAHHHT"));
	hash_insert(tisch, 22, heapstr("book of the dead"));
	printf("1: %s\n", (char *)hash_get(tisch, 1));
	printf("11: %s\n", (char *)hash_get(tisch, 11));
	printf("22: %s\n", (char *)hash_get(tisch, 22));
	//delete_hashtable(tisch);

	//MORE ARENA
	char *str = arena_malloc(250);
	char *str2 = arena_malloc(50);
	ft_memcpy(str, "this is not a test", 19);
	printf("arena: %s\n", str);
	ft_memcpy(str2, "abcde", 6);
	printf("str2: %s, addr: %lu\n", str2, (size_t)(void*)str2);
	arena_free(str2);
	char *str3 = arena_malloc(40);
	ft_memcpy(str3, "are you out of y", 18);
	printf("str: (%s,%lu)  str3: (%s,%lu)\n", str,(size_t)(void*)str,
		 str3,(size_t)(void*)str3);
	arena_free(str2);
	for (int i = 0; i < 2000; i++)
	{
		void *baal = arena_malloc(10000);
		printf("ptr: %zu\n", (size_t)baal);
		if (i%2)
			arena_free(baal);
	} 
	arena_destroy();
	return 0; */
	t_window win;
	t_player player;
	t_config cfg;
	for (float x = -TWOPI; x < 3; x++)
	{
		printf("fo: %f   math.sin(): %f, ft_sin(): %f\n", x, sin(x), ft_sin(x));
	}
	if (ac != 2)
		terminate("Usage: ./cub3D map.cub");
	ft_bzero(&cfg, sizeof(cfg));
	parse_cub(av[1], &cfg);
	//cub_debug(&cfg);
	win.player = &player;
	win.cfg = &cfg;
	init_player(&win);
	win.map = cfg.map;
	make_window(&win, &player);
	cub_free(&cfg);
	arena_destroy();
}
