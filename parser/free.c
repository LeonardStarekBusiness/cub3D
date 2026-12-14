/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/12/14 09:10:35 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	free_map(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
	{
		arena_free(map[i]);
		i++;
	}
	arena_free(map);
}

void	cub_free(t_config *cfg)
{
	if (!cfg)
		return ;
	arena_free(cfg->tex_no);
	arena_free(cfg->tex_so);
	arena_free(cfg->tex_we);
	arena_free(cfg->tex_ea);
	free_map(cfg->map);
	cfg->tex_no = NULL;
	cfg->tex_so = NULL;
	cfg->tex_we = NULL;
	cfg->tex_ea = NULL;
	cfg->map = NULL;
}

void	parse_fail(t_parse *p, const char *msg)
{
	ft_putendl_fd("Error", 2);
	ft_putendl_fd((char *)msg, 2);
	if (p)
	{
		if (p->fd >= 0)
			close(p->fd);
		ft_lstclear(&p->lines, arena_free);
		cub_free(p->cfg);
	}
	exit(1);
}
