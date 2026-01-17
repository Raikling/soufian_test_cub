#include "../../include/cub3d.h"

int	init_textures(t_game *game)
{
	game->texture.north = NULL;
	game->texture.south = NULL;
	game->texture.east = NULL;
	game->texture.west = NULL;
	game->texture.width = 0;
	game->texture.height = 0;
	return (1);
}

static int	load_texture_file(t_game *game, void **tex, char **addr, char *path)
{
	*tex = mlx_xpm_file_to_image(game->mlx.mlx, path,
			&game->texture.width, &game->texture.height);
	if (!*tex)
		return (0);
	*addr = mlx_get_data_addr(*tex, &game->texture.bpp,
			&game->texture.line_len, &game->texture.endian);
	if (!*addr)
		return (0);
	return (1);
}

int	load_all_textures(t_game *game)
{
	if (!load_texture_file(game, &game->texture.north, &game->texture.n_addr,
			game->data.north_texture_path))
		return (0);
	if (!load_texture_file(game, &game->texture.south, &game->texture.s_addr,
			game->data.south_texture_path))
		return (0);
	if (!load_texture_file(game, &game->texture.east, &game->texture.e_addr,
			game->data.east_texture_path))
		return (0);
	if (!load_texture_file(game, &game->texture.west, &game->texture.w_addr,
			game->data.west_texture_path))
		return (0);
	return (1);
}

void	destroy_textures(t_game *game)
{
	if (game->texture.north)
		mlx_destroy_image(game->mlx.mlx, game->texture.north);
	if (game->texture.south)
		mlx_destroy_image(game->mlx.mlx, game->texture.south);
	if (game->texture.east)
		mlx_destroy_image(game->mlx.mlx, game->texture.east);
	if (game->texture.west)
		mlx_destroy_image(game->mlx.mlx, game->texture.west);
}