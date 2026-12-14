/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/12/14 09:09:15 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	take_row(t_parse *p, char *s, int gap)
{
	size_t	len;

	if (gap)
		parse_fail(p, "empty line inside the map");
	if (is_ident_line(s))
		parse_fail(p, "map must be the last element");
	if (!map_chars(s))
		parse_fail(p, "invalid character in the map");
	len = ft_strlen(s);
	if ((int)len > p->cfg->map_w)
		p->cfg->map_w = (int)len;
	p->cfg->map_h++;
}

static void	measure(t_parse *p)
{
	t_list	*node;
	char	*line;
	int		gap;

	node = p->map;
	gap = 0;
	while (node)
	{
		line = node->content;
		if (line[0] == '\0')
			gap = 1;
		else
			take_row(p, line, gap);
		node = node->next;
	}
	if (p->cfg->map_h == 0)
		parse_fail(p, "empty map");
}

static char	*pad_row(t_parse *p, char *src)
{
	char	*row;
	int		i;
	int		w;

	w = p->cfg->map_w;
	row = arena_malloc((size_t)w + 1);
	if (!row)
		parse_fail(p, "malloc failed");
	i = 0;
	while (src[i] && i < w)
	{
		row[i] = src[i];
		i++;
	}
	while (i < w)
	{
		row[i] = ' ';
		i++;
	}
	row[w] = '\0';
	return (row);
}

static void	alloc_rows(t_parse *p)
{
	int	y;

	p->cfg->map = arena_malloc(sizeof(char *) * ((size_t)p->cfg->map_h + 1));
	if (!p->cfg->map)
		parse_fail(p, "malloc failed");
	y = 0;
	while (y <= p->cfg->map_h)
	{
		p->cfg->map[y] = NULL;
		y++;
	}
}

void	parse_map(t_parse *p)
{
	t_list	*node;
	char	*line;
	int		y;

	measure(p);
	alloc_rows(p);
	node = p->map;
	y = 0;
	while (node && y < p->cfg->map_h)
	{
		line = node->content;
		if (line[0] != '\0')
		{
			p->cfg->map[y] = pad_row(p, line);
			y++;
		}
		node = node->next;
	}
}
