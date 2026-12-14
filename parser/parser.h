/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:00:00 by saecker           #+#    #+#             */
/*   Updated: 2026/12/14 09:08:57 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "../libft/get_next_line_bonus.h"
# include "../libft/libft.h"
# include "../arena/arena.h"

# define GOT_NO 1
# define GOT_SO 2
# define GOT_WE 4
# define GOT_EA 8
# define GOT_F 16
# define GOT_C 32
# define GOT_ALL 63

/*
 * Parsed mandatory cub3D scene. Rendering code should consume this struct
 * and should not read the .cub file itself.
 *
 * Ownership
 *   parse_cub() fills cfg. Every pointer it stores is malloc'd.
 *   On success the caller owns cfg and must pass it to cub_free().
 *   On failure the process prints
 *     Error
 *     <message>
 *   to stderr, frees anything already allocated and exits with status 1.
 *   parse_cub() does not return in that case.
 *
 * Textures
 *   tex_no, tex_so, tex_we and tex_ea are filesystem paths.
 *   The parser only checks that each path is a readable regular file.
 *   Decoding the XPM (mlx_xpm_file_to_image) is left to the renderer.
 *   Paths are resolved relative to the process working directory.
 *
 * Colours
 *   floor and ceiling channels r, g, b are in 0..255.
 *   packed is (r << 16) | (g << 8) | b, i.e. 0x00RRGGBB.
 *
 * Map
 *   map has map_h rows and map_w columns. map[map_h] is NULL.
 *   map[y][x] is one cell. Row 0 is the first map line in the file
 *   and column 0 is its first character (top-left).
 *   Shorter lines are padded on the right with ' ', so an irregular
 *   outline stays in the grid. Do not trim those spaces: they are outside.
 *   After a successful parse the only cells are '0', '1' and ' '.
 *   '1' wall, '0' floor, ' ' void. The player cell is stored as '0'.
 *   player_x is the column, player_y is the row.
 *   player_dir is 'N', 'S', 'E' or 'W':
 *     N looks toward decreasing y, S toward increasing y,
 *     E toward increasing x, W toward decreasing x.
 *   Closure is 8-directional: every '0' must have all eight neighbours
 *   inside the grid and none of them may be ' '. Walls may touch void.
 *
 * Call from the renderer, after checking argc == 2:
 *   t_config cfg;
 *
 *   parse_cub(argv[1], &cfg);
 *   // cfg is complete here. cub_debug(&cfg) prints it to stdout.
 *   cub_free(&cfg);
 */

typedef struct s_rgb
{
	int	r;
	int	g;
	int	b;
	int	packed;
}	t_rgb;

typedef struct s_config
{
	char	*tex_no;
	char	*tex_so;
	char	*tex_we;
	char	*tex_ea;
	t_rgb	floor;
	t_rgb	ceiling;
	char	**map;
	int		map_w;
	int		map_h;
	int		player_x;
	int		player_y;
	char	player_dir;
}	t_config;

typedef struct s_parse
{
	t_config	*cfg;
	t_list		*lines;
	t_list		*map;
	int			fd;
	int			got;
}	t_parse;


int		parse_cub(const char *path, t_config *cfg);
void	cub_free(t_config *cfg);
void	cub_debug(const t_config *cfg);

int		is_ws(char c);
char	*skip_ws(char *s);
int		is_ws_line(char *s);
int		map_chars(char *s);
int		is_map_line(char *s);
int		match_id(char *s, char *id);
int		is_ident_line(char *s);
void	set_tex(t_parse *p, char **slot, int bit, char *raw);
void	set_color(t_parse *p, t_rgb *dst, int bit, char *raw);
void	apply_ident(t_parse *p, char *line);
void	parse_fail(t_parse *p, const char *msg);
void	check_ext(const char *path, t_parse *p);
void	read_lines(const char *path, t_parse *p);
void	parse_headers(t_parse *p);
void	parse_map(t_parse *p);
void	check_player(t_parse *p);
void	check_closed(t_parse *p);

#endif
