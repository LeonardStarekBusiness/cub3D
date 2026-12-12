/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	route_line(t_parse *p, t_list *node)
{
	if (is_ident_line(node->content))
		apply_ident(p, node->content);
	else if (is_map_line(node->content))
		p->map = node;
	else
		parse_fail(p, "unknown element");
}

void	parse_headers(t_parse *p)
{
	t_list	*node;

	node = p->lines;
	while (node && !p->map)
	{
		if (!is_ws_line(node->content))
			route_line(p, node);
		node = node->next;
	}
}

int	parse_cub(const char *path, t_config *cfg)
{
	t_parse	p;

	if (!cfg)
		parse_fail(NULL, "missing config");
	ft_bzero(cfg, sizeof(t_config));
	ft_bzero(&p, sizeof(t_parse));
	p.cfg = cfg;
	p.fd = -1;
	check_ext(path, &p);
	read_lines(path, &p);
	parse_headers(&p);
	if (!p.map)
	{
		if (p.got != GOT_ALL)
			parse_fail(&p, "missing texture or color");
		parse_fail(&p, "empty map");
	}
	parse_map(&p);
	if (p.got != GOT_ALL)
		parse_fail(&p, "missing texture or color");
	check_player(&p);
	check_closed(&p);
	ft_lstclear(&p.lines, free);
	return (0);
}
