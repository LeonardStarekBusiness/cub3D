/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saecker <saecker@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/11/10 08:00:00 by saecker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	is_ws(char c)
{
	if (c == ' ' || (c >= 9 && c <= 13))
		return (1);
	return (0);
}

char	*skip_ws(char *s)
{
	while (is_ws(*s))
		s++;
	return (s);
}

int	is_ws_line(char *s)
{
	while (*s)
	{
		if (!is_ws(*s))
			return (0);
		s++;
	}
	return (1);
}

int	map_chars(char *s)
{
	while (*s)
	{
		if (*s != '0' && *s != '1' && *s != ' ' && *s != 'N'
			&& *s != 'S' && *s != 'E' && *s != 'W')
			return (0);
		s++;
	}
	return (1);
}

int	is_map_line(char *s)
{
	int	body;

	body = 0;
	if (!map_chars(s))
		return (0);
	while (*s)
	{
		if (*s != ' ')
			body = 1;
		s++;
	}
	return (body);
}
