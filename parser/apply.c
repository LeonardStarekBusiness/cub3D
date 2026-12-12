/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	apply_ident(t_parse *p, char *line)
{
	char	*s;

	s = skip_ws(line);
	if (match_id(s, "NO"))
		set_tex(p, &p->cfg->tex_no, GOT_NO, s + 2);
	else if (match_id(s, "SO"))
		set_tex(p, &p->cfg->tex_so, GOT_SO, s + 2);
	else if (match_id(s, "WE"))
		set_tex(p, &p->cfg->tex_we, GOT_WE, s + 2);
	else if (match_id(s, "EA"))
		set_tex(p, &p->cfg->tex_ea, GOT_EA, s + 2);
	else if (match_id(s, "F"))
		set_color(p, &p->cfg->floor, GOT_F, s + 1);
	else if (match_id(s, "C"))
		set_color(p, &p->cfg->ceiling, GOT_C, s + 1);
	else
		parse_fail(p, "unknown element");
}
