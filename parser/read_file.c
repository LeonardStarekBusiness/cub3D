/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/12/14 09:09:49 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <fcntl.h>
#include <sys/stat.h>

void	check_ext(const char *path, t_parse *p)
{
	size_t	n;

	if (!path)
		parse_fail(p, "missing scene path");
	n = ft_strlen(path);
	if (n < 4 || ft_strncmp(path + (n - 4), ".cub", 4) != 0)
		parse_fail(p, "file must end with .cub");
}

static void	strip_nl(char *s)
{
	size_t	n;

	n = ft_strlen(s);
	if (n > 0 && s[n - 1] == '\n')
	{
		s[n - 1] = '\0';
		n--;
	}
	if (n > 0 && s[n - 1] == '\r')
		s[n - 1] = '\0';
}

static void	push_line(t_parse *p, char *line)
{
	t_list	*node;

	strip_nl(line);
	node = ft_lstnew(line);
	if (!node)
	{
		arena_free(line);
		parse_fail(p, "malloc failed");
	}
	ft_lstadd_back(&p->lines, node);
}

static int	file_ok(int fd)
{
	struct stat	st;

	if (fstat(fd, &st) < 0)
		return (0);
	if (!S_ISREG(st.st_mode))
		return (0);
	return (1);
}

void	read_lines(const char *path, t_parse *p)
{
	char	*line;

	p->fd = open(path, O_RDONLY);
	if (p->fd < 0)
		parse_fail(p, "cannot open file");
	if (!file_ok(p->fd))
		parse_fail(p, "not a regular file");
	line = get_next_line(p->fd);
	while (line)
	{
		push_line(p, line);
		line = get_next_line(p->fd);
	}
	close(p->fd);
	p->fd = -1;
}
