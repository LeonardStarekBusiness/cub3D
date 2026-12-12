/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	scan_row(t_parse *p, int y, int *n)
{
	int		x;
	char	c;

	x = 0;
	while (x < p->cfg->map_w)
	{
		c = p->cfg->map[y][x];
		if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		{
			*n = *n + 1;
			p->cfg->player_x = x;
			p->cfg->player_y = y;
			p->cfg->player_dir = c;
			p->cfg->map[y][x] = '0';
		}
		x++;
	}
}

void	check_player(t_parse *p)
{
	int	y;
	int	n;

	n = 0;
	y = 0;
	while (y < p->cfg->map_h)
	{
		scan_row(p, y, &n);
		y++;
	}
	if (n == 0)
		parse_fail(p, "map has no player");
	if (n > 1)
		parse_fail(p, "map has more than one player");
}

static int	side_open(t_config *cfg, int y, int x)
{
	if (y < 0 || x < 0 || y >= cfg->map_h || x >= cfg->map_w)
		return (1);
	if (cfg->map[y][x] == ' ')
		return (1);
	return (0);
}

static int	cell_open(t_config *cfg, int y, int x)
{
	int	dy;
	int	dx;

	dy = -1;
	while (dy <= 1)
	{
		dx = -1;
		while (dx <= 1)
		{
			if ((dy != 0 || dx != 0) && side_open(cfg, y + dy, x + dx))
				return (1);
			dx++;
		}
		dy++;
	}
	return (0);
}

void	check_closed(t_parse *p)
{
	int	y;
	int	x;

	y = 0;
	while (y < p->cfg->map_h)
	{
		x = 0;
		while (x < p->cfg->map_w)
		{
			if (p->cfg->map[y][x] == '0' && cell_open(p->cfg, y, x))
				parse_fail(p, "map is not closed by walls");
			x++;
		}
		y++;
	}
}
