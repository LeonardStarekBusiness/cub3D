/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "../libft/libft.h"

static void	put_hex(unsigned int n)
{
	char	*base;
	char	buf[8];
	int		i;

	base = "0123456789ABCDEF";
	i = 7;
	while (i >= 0)
	{
		buf[i] = base[n % 16];
		n = n / 16;
		i--;
	}
	ft_putstr_fd("0x", 1);
	write(1, buf, 8);
}

static void	print_tex(char *tag, char *path)
{
	ft_putstr_fd(tag, 1);
	ft_putendl_fd(path, 1);
}

static void	print_rgb(char *tag, t_rgb color)
{
	ft_putstr_fd(tag, 1);
	ft_putnbr_fd(color.r, 1);
	ft_putstr_fd(",", 1);
	ft_putnbr_fd(color.g, 1);
	ft_putstr_fd(",", 1);
	ft_putnbr_fd(color.b, 1);
	ft_putstr_fd(" ", 1);
	put_hex((unsigned int)color.packed);
	ft_putchar_fd('\n', 1);
}

static void	print_meta(const t_config *cfg)
{
	ft_putstr_fd("player ", 1);
	ft_putnbr_fd(cfg->player_x, 1);
	ft_putstr_fd(" ", 1);
	ft_putnbr_fd(cfg->player_y, 1);
	ft_putstr_fd(" ", 1);
	ft_putchar_fd(cfg->player_dir, 1);
	ft_putstr_fd("\nsize ", 1);
	ft_putnbr_fd(cfg->map_w, 1);
	ft_putstr_fd(" ", 1);
	ft_putnbr_fd(cfg->map_h, 1);
	ft_putchar_fd('\n', 1);
}

void	cub_debug(const t_config *cfg)
{
	int	y;

	if (!cfg || !cfg->map)
		return ;
	print_tex("NO ", cfg->tex_no);
	print_tex("SO ", cfg->tex_so);
	print_tex("WE ", cfg->tex_we);
	print_tex("EA ", cfg->tex_ea);
	print_rgb("F ", cfg->floor);
	print_rgb("C ", cfg->ceiling);
	print_meta(cfg);
	ft_putendl_fd("map", 1);
	y = 0;
	while (y < cfg->map_h)
	{
		ft_putendl_fd(cfg->map[y], 1);
		y++;
	}
}
