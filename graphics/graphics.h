/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 17:55:01 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/12 22:19:39 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICS_H
# define GRAPHICS_H
# include <mlx.h>
# include "../math/complex_math.h"
# include "../arena/arena.h"
# include "../parser/parser.h"
# define KEY_C 99
# define ARROW_LEFT   65361
# define ARROW_UP     65362
# define ARROW_RIGHT  65363
# define ARROW_DOWN   65364
# define BLACK		0x000000
# define WHITE		0xFFFFFF
# define RED		0xFF0000
# define GREEN		0x00FF00
# define BLUE		0x0000FF
# define YELLOW		0xFFFF00
# define CYAN		0x00FFFF
# define MAGENTA	0xFF00FF
# define ORANGE		0xFFA500
# define PURPLE		0x800080
# define GREY		0x808080
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# ifndef DEBUG
#  define DEBUG 0
# endif
# ifndef BLOCK_SIZE
#  define BLOCK_SIZE 128
# endif
# ifndef WIN_SIZE
#  define WIN_SIZE 1000
# endif

typedef struct	s_player
{
	t_vector	pos;
	double		angle;

	_Bool key_up;
	_Bool key_down;
	_Bool key_left;
	_Bool key_right;

	_Bool left_rotate;
	_Bool right_rotate;
}				t_player;

typedef struct s_window
{
	void		*mlx;
	void		*window;
	void		*img;
	int			*addr;
	int			bpp;
	int			line_len;
	int			endian;

	t_player	*player;

	char		**map;
	t_config	*cfg;
}				t_window;

void	init_player(t_window *window);
void	make_window(t_window *win, t_player *player);
void	ft_put_pixel(t_window *win, t_vector pixel, int color);

#endif //GRAPHICS_H
