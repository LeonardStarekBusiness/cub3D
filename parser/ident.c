/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ident.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/12/14 09:09:57 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <fcntl.h>
#include <sys/stat.h>

int	match_id(char *s, char *id)
{
	size_t	n;

	n = ft_strlen(id);
	if (ft_strncmp(s, id, n) != 0)
		return (0);
	if (s[n] != '\0' && !is_ws(s[n]))
		return (0);
	return (1);
}

int	is_ident_line(char *s)
{
	s = skip_ws(s);
	if (match_id(s, "NO") || match_id(s, "SO"))
		return (1);
	if (match_id(s, "WE") || match_id(s, "EA"))
		return (1);
	if (match_id(s, "F") || match_id(s, "C"))
		return (1);
	return (0);
}

static char	*dup_path(t_parse *p, char *raw)
{
	size_t	a;
	size_t	b;
	char	*path;

	a = 0;
	while (is_ws(raw[a]))
		a++;
	b = ft_strlen(raw);
	while (b > a && is_ws(raw[b - 1]))
		b--;
	if (a == b)
		parse_fail(p, "missing texture path");
	path = ft_substr(raw, (unsigned int)a, b - a);
	if (!path)
		parse_fail(p, "malloc failed");
	a = 0;
	while (path[a] && !is_ws(path[a]))
		a++;
	if (path[a])
	{
		arena_free(path);
		parse_fail(p, "invalid texture path");
	}
	return (path);
}

static void	open_tex(t_parse *p, char *path)
{
	int			fd;
	struct stat	st;

	fd = open(path, O_RDONLY);
	if (fd < 0 || fstat(fd, &st) < 0 || !S_ISREG(st.st_mode))
	{
		if (fd >= 0)
			close(fd);
		arena_free(path);
		parse_fail(p, "invalid texture path");
	}
	close(fd);
}

void	set_tex(t_parse *p, char **slot, int bit, char *raw)
{
	char	*path;

	if (p->got & bit)
		parse_fail(p, "duplicate texture");
	path = dup_path(p, raw);
	open_tex(p, path);
	*slot = path;
	p->got |= bit;
}
