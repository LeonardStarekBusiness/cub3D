/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 17:55:01 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 15:40:43 by baal             ###   ########.fr       */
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

float	abs_float(float num)
{
	if (num > 0)
		return (num);
	return (-num);
}

int		ftoi(float num)
{
	float	a = abs_float(num);
	if ((a - ft_floor(a)) > 0.5)
		return (ft_ceil(num));
	return (ft_floor(num));
}

void	ft_put_pixel(t_window *win, t_vector pixel, int color)
{
	if (pixel.x >= WIN_SIZE || pixel.y >= WIN_SIZE || pixel.x < 0 || pixel.y < 0)
		return ;
	win->addr[(int)pixel.y * (win->line_len / 4) + (int)pixel.x]
		= color;
	/*win->addr[(int)pixel.y * (win->line_len / 4) + (int)(pixel.x + 1)]
		= color;
	win->addr[(int)(pixel.y + 1) * (win->line_len / 4) + (int)pixel.x]
		= color;
	win->addr[(int)(pixel.y + 1) * (win->line_len / 4) + (int)(pixel.x + 1)]
		= color;*/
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
	arena_destroy();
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

#include <math.h>

t_vector	translate(t_vector pos)
{
	pos.x /= BLOCK_SIZE;
	pos.y /= BLOCK_SIZE;
	return pos;
}

_Bool touch(t_vector pos, t_window *win)
{
	return (win->map[(int)pos.y / BLOCK_SIZE][(int)pos.x / BLOCK_SIZE] == '1');
}

void move_player(t_window *win)
{
	int speed = 6;
	float angle_speed = 0.07;
	t_player *player = win->player;
	float cos_angle = cos(player->angle);
	float sin_angle = sin(player->angle);

	if (player->left_rotate)
		player->angle -= angle_speed;
	if (player->right_rotate)
		player->angle += angle_speed;
	if (player->angle > TWOPI)
		player->angle = 0;
	if (player->angle < -TWOPI)
		player->angle = 0;

	if (player->key_down)
	{
		player->pos.x -= cos_angle * speed;
		player->pos.y -= sin_angle * speed;
		if (touch(player->pos, win))
		{
			player->pos.x += cos_angle * speed;
			player->pos.y += sin_angle * speed;
		}
	}
	if (player->key_up)
	{
		player->pos.x += cos_angle * speed;
		player->pos.y += sin_angle * speed;
		if (touch(player->pos, win))
		{
			player->pos.x -= cos_angle * speed;
			player->pos.y -= sin_angle * speed;
		}
	}
	if (player->key_right)
	{
		player->pos.x -= sin_angle * speed;
		player->pos.y += cos_angle * speed;
		if (touch(player->pos, win))
		{
			player->pos.x += sin_angle * speed;
			player->pos.y -= cos_angle * speed;
		}
	}
	if (player->key_left)
	{
		player->pos.x += sin_angle * speed;
		player->pos.y -= cos_angle * speed;
		if (touch(player->pos, win))
		{
			player->pos.x -= sin_angle * speed;
			player->pos.y += cos_angle * speed;
		}
	}
}

float distance(float x, float y)
{
	return fast_sqrt(x * x + y * y);
}


float fixed_dist(float x1, float y1, float x2, float y2, float p_angle)
{
	float delta_x = x2 - x1;
	float delta_y = y2 - y1;
	float angle = atan2(delta_y, delta_x) - p_angle;
	float fix_dist = distance(delta_x, delta_y) * cos(angle);
	return fix_dist;
}

void	draw_line(t_window *win, t_vector start, int i)
{
	float cos_angle = cos(start.x);
	float sin_angle = sin(start.x);
	t_vector ray = win->player->pos;
	ray.x += cos_angle;
	ray.y += sin_angle;
	while (!touch(ray, win))
	{
		if (DEBUG)
			ft_put_pixel(win, ray, BLUE);
		ray.x += cos_angle;
		ray.y += sin_angle;
	}
	if(!DEBUG)
	{
		float dist = fixed_dist(win->player->pos.x, win->player->pos.y, ray.x, ray.y, win->player->angle);
		float height = ft_clamp(64 / abs_float(dist), 0, 1) * (WIN_SIZE);
		int start_y = (WIN_SIZE - height) / 2;
		int end = start_y + height;
		for (int j = 0; j < start_y; j++)
			ft_put_pixel(win, (t_vector){i, j}, win->cfg->ceiling.packed);
		while(start_y < end)
		{
			ft_put_pixel(win, (t_vector){i, start_y}, (int)ft_clamp((1 + (height / 2)), 1, 255));
			start_y++;
		}
		while (start_y < WIN_SIZE)
		{
			ft_put_pixel(win, (t_vector){i, start_y}, win->cfg->floor.packed);
			start_y++;
		}
	}
}

int	draw_window(void *win)
{
	t_window	*window;
	

	window = (t_window *)win;
	move_player(window);
	t_vector pos = window->player->pos;
	// draw player
	for (int x = 0; x < WIN_SIZE; x++)
	{
		for (int y = 0; y < WIN_SIZE; y++)
		{
			if (!DEBUG)
				ft_put_pixel(win, (t_vector){x,y}, 0);
			else
			{
				t_vector	posi = translate((t_vector){x,y});
				if (window->map[(int)posi.y] && window->map[(int)posi.y][(int)posi.x] == '1')
					ft_put_pixel(win, (t_vector){x,y}, RED);
				else if (abs_float(pos.x - x) < 25 && abs_float(pos.y - y) < 25)
					ft_put_pixel(win, (t_vector){x,y}, CYAN);
				else
					ft_put_pixel(win, (t_vector){x,y}, 0);
			}
		}
	}
	float fov = PI / 3 / WIN_SIZE;
	float startx = window->player->angle - PI / 6;
	int i = 0;
	while (i < WIN_SIZE)
	{
		draw_line(window, (t_vector){startx, i}, i);
		startx += fov;
		i++;
	}
	// update buffer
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
	//mlx_hook(win->window, 12, 1L << 15, draw_window, win);
	mlx_hook(win->window, 2, 1L << 0, key_hook, win);
	mlx_hook(win->window, 3, 1L << 1, key_release, win);
	// mlx_hook(win->window, 4, 1L << 2, mouse_hook, win);
	mlx_loop_hook(win->mlx, draw_window, win);
	mlx_loop(win->mlx);
}

void	init_player(t_window *window)
{
	t_player	*player;

	player = window->player;
	player->pos = (t_vector){window->cfg->player_x * BLOCK_SIZE,
		window->cfg->player_y * BLOCK_SIZE};
	if (window->cfg->player_dir == 'N')
		player->angle = -HALFPI;
	else if (window->cfg->player_dir == 'E')
		player->angle = 0;
	else if (window->cfg->player_dir == 'W')
		player->angle = PI;
	else if (window->cfg->player_dir == 'S')
		player->angle = HALFPI;
	player->left_rotate = 0;
	player->right_rotate = 0;
	player->key_up = 0;
	player->key_down = 0;
	player->key_left = 0;
	player->key_right = 0;
}

