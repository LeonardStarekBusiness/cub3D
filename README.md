# cub3D

Parser for the mandatory cub3D scene file. Raycasting and MiniLibX are not
part of this build. A teammate can render from the struct in `include/cub3d.h`.

`libft/` is the libft from [Minitalk2](https://github.com/Fastgirl32/Minitalk2)
(saecker). The `libft2` repository was not on GitHub. `get_next_line/` is
copied from [get_next_line2](https://github.com/Fastgirl32/get_next_line2).
`get_next_line.c` calls libft instead of `get_next_line_utils.c`, so the
duplicate `ft_*` symbols are not linked. That utils file is her original
source and is not part of the binary. Her `ft_strjoin` there frees its first
argument; the libft one does not.

## Build

```sh
make
make clean
make fclean
make re
```

`make` uses `-Wall -Wextra -Werror` and builds `libft/libft.a` (including the
bonus list functions). MiniLibX is not required and is not linked.

## Run

From the repository root, one argument, a file whose name ends in `.cub`:

```sh
./cub3D maps/minimal.cub
```

On success the program prints the parsed scene and exits 0. Texture paths are
relative to the current working directory. On error it prints `Error` and a
message on stderr and exits 1.

```sh
sh tests/run.sh
```

Valid scenes live in `maps/`. Rejected ones live in `maps/invalid/`.
The files in `textures/` are placeholders so the parser can check that a
texture path is a readable file. They are not real XPM images. The renderer
still has to load them.

## For the renderer

Call `parse_cub` after checking that there is exactly one argument. It fills
a `t_config` and, on any scene error, prints the message and exits. It does
not return in that case.

```c
t_config	cfg;

parse_cub(argv[1], &cfg);
/* cfg.tex_no, cfg.floor.packed, cfg.map, cfg.player_x, cfg.player_dir */
cub_free(&cfg);
```

`cub_debug` prints the same text as `./cub3D`. The field comments in
`include/cub3d.h` describe ownership, the packed colour, the padded map and
the player direction.
