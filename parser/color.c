/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	parse_byte(t_parse *p, char **s)
{
	int	v;

	while (is_ws(**s))
		(*s)++;
	if (!ft_isdigit((unsigned char)**s))
		parse_fail(p, "invalid color");
	v = 0;
	while (ft_isdigit((unsigned char)**s))
	{
		v = v * 10 + (**s - '0');
		if (v > 255)
			parse_fail(p, "color out of range");
		(*s)++;
	}
	return (v);
}

static void	expect_comma(t_parse *p, char **s)
{
	while (is_ws(**s))
		(*s)++;
	if (**s != ',')
		parse_fail(p, "invalid color");
	(*s)++;
}

void	set_color(t_parse *p, t_rgb *dst, int bit, char *raw)
{
	char	*s;

	if (p->got & bit)
		parse_fail(p, "duplicate color");
	s = raw;
	dst->r = parse_byte(p, &s);
	expect_comma(p, &s);
	dst->g = parse_byte(p, &s);
	expect_comma(p, &s);
	dst->b = parse_byte(p, &s);
	while (is_ws(*s))
		s++;
	if (*s != '\0')
		parse_fail(p, "invalid color");
	dst->packed = (dst->r << 16) | (dst->g << 8) | dst->b;
	p->got |= bit;
}
