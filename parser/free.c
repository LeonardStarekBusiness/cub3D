/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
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
		free(map[i]);
		i++;
	}
	free(map);
}

void	cub_free(t_config *cfg)
{
	if (!cfg)
		return ;
	free(cfg->tex_no);
	free(cfg->tex_so);
	free(cfg->tex_we);
	free(cfg->tex_ea);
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
		ft_lstclear(&p->lines, free);
		cub_free(p->cfg);
	}
	exit(1);
}
