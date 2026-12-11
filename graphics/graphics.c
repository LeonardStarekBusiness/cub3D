/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 17:55:01 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/11 23:31:10 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "graphics.h"
# include <mlx.h>
# include <stdlib.h>

int		abs_int(int num)
{
	if (num > 0)
		return (num);
	return (-num);
}

double	abs_float(double num)
{
	if (num > 0)
		return (num);
	return (-num);
}

void	ft_put_pixel(t_window *win, t_vector pixel, int color)
{
	win->addr[(int)pixel.y * (win->line_len / 4) + (int)pixel.x]
		= color;
	win->addr[(int)pixel.y * (win->line_len / 4) + (int)(pixel.x + 1)]
		= color;
	win->addr[(int)(pixel.y + 1) * (win->line_len / 4) + (int)pixel.x]
		= color;
	win->addr[(int)(pixel.y + 1) * (win->line_len / 4) + (int)(pixel.x + 1)]
		= color;
}

int	window_exit(void *data)
{
	t_window	*window;

	window = (t_window *)data;
	if (!window)
		exit(0);
	if (window->img)
		mlx_destroy_image(window->mlx, window->img);
	if (window->window)
		mlx_destroy_window(window->mlx, window->window);
	if (window->mlx)
	{
		mlx_destroy_display(window->mlx);
		free(window->mlx);
	}
	exit(0);
	return (0);
}

int	key_hook(int key, void *data)
{
	t_window	*win;

	win = data;
	if (key == ARROW_LEFT)
		win->player->left_rotate = 1;
	if (key == ARROW_RIGHT)
		win->player->right_rotate = 1;
	if (key == KEY_W)
		win->player->key_up = 1;
	if (key == KEY_A)
		win->player->key_left = 1;
	if (key == KEY_S)
		win->player->key_down = 1;
	if (key == KEY_D)
		win->player->key_right = 1;
	else if (key == 65307)
	{
		window_exit(win);
		return (0);
	}
	return (0);
}

int	key_release(int key, void *data)
{
	t_window	*win;

	win = data;
	if (key == ARROW_LEFT)
		win->player->left_rotate = 0;
	if (key == ARROW_RIGHT)
		win->player->right_rotate = 0;
	if (key == KEY_W)
		win->player->key_up = 0;
	if (key == KEY_A)
		win->player->key_left = 0;
	if (key == KEY_S)
		win->player->key_down = 0;
	if (key == KEY_D)
		win->player->key_right = 0;
	return (0);
}

int	move_player(t_player *player)
{
	double cos_angle = ft_cos(player->angle);
	double sin_angle = ft_sin(player->angle);
	t_vector *pos = &player->pos;
	
	if (player->left_rotate)
		player->angle -= 0.1;
	if (player->right_rotate)
		player->angle += 0.1;
	if (player->angle > TWOPI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = TWOPI;

	if (player->key_up)
	{
		pos->x += cos_angle * 2;
		pos->y += sin_angle * 2;
	}
	if (player->key_down)
	{
		pos->x -= cos_angle * 2;
		pos->y -= sin_angle * 2;
	}
	if (player->key_left)
	{
		pos->x += cos_angle * 2;
		pos->y -= sin_angle * 2;
	}
	if (player->key_right)
	{
		pos->x -= cos_angle * 2;
		pos->y += sin_angle * 2;
	}
	return (0);
}


int	translate(int x)
{
	int pos = (((double)x / (double)WIN_SIZE * 8.0));
	return pos;
}

int	draw_window(void *win)
{
	t_window	*window;
	t_vector	pos;

	window = (t_window *)win;
	move_player(window->player);
	pos = window->player->pos;
	for (int x = 0; x < WIN_SIZE; x++)
	{
		for (int y = 0; y < WIN_SIZE; y++)
		{
			if (window->map[translate(x)][translate(y)] == '1')
				ft_put_pixel(win, (t_vector){x,y}, RED);
			else if (abs_float(pos.x - x) < 25 && abs_float(pos.y - y) < 25)
				ft_put_pixel(win, (t_vector){x,y}, CYAN);
			else
				ft_put_pixel(win, (t_vector){x,y}, 0);
		}
	}
	mlx_put_image_to_window(window->mlx, window->window, window->img, window->endian, window->endian);
	return 0;
}

void	make_window(t_window *win, t_player *player)
{
	win->mlx = mlx_init();
	win->window = mlx_new_window(win->mlx, WIN_SIZE,
			WIN_SIZE, "Test42");
	win->img = mlx_new_image(win->mlx, WIN_SIZE, WIN_SIZE);
	win->addr = (int *)mlx_get_data_addr(win->img,
			&win->bpp,
			&win->line_len,
			&win->endian);
	win->player = player;
	mlx_hook(win->window, 17, 1L << 17, window_exit, win);
	mlx_hook(win->window, 12, 1L << 15, draw_window, win);
	mlx_hook(win->window, 2, 1L << 0, key_hook, win);
	mlx_hook(win->window, 3, 1L << 1, key_release, win);
	// mlx_hook(win->window, 4, 1L << 2, mouse_hook, win);
	mlx_loop_hook(win->mlx, draw_window, win);
	mlx_loop(win->mlx);
}

void	init_player(t_player *player)
{
	player->pos = (t_vector){WIN_SIZE / 2, WIN_SIZE / 2};
	player->angle = HALFPI;
	player->left_rotate = 0;
	player->right_rotate = 0;
	player->key_up = 0;
	player->key_down = 0;
	player->key_left = 0;
	player->key_right = 0;
}

