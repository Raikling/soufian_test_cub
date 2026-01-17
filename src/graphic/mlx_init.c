#include "../../include/cub3d.h"

int	init_mlx(t_game *game)
{
	game->mlx.mlx = mlx_init();
	if (!game->mlx.mlx)
		return (0);
	game->mlx.win = mlx_new_window(game->mlx.mlx, SCREEN_WIDTH,
			SCREEN_HEIGHT, "Cub3D");
	if (!game->mlx.win)
		return (0);
	game->mlx.img = mlx_new_image(game->mlx.mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!game->mlx.img)
		return (0);
	game->mlx.addr = mlx_get_data_addr(game->mlx.img,
			&game->mlx.bit_per_pixel, &game->mlx.line_length, &game->mlx.endian);
	if (!game->mlx.addr)
		return (0);
	return (1);
}

void	cleanup_mlx(t_game *game)
{
	if (game->mlx.img)
		mlx_destroy_image(game->mlx.mlx, game->mlx.img);
	if (game->mlx.win)
		mlx_destroy_window(game->mlx.mlx, game->mlx.win);
	if (game->mlx.mlx)
	{
		mlx_destroy_display(game->mlx.mlx);
		free(game->mlx.mlx);
	}
}

void	put_pixel(t_mlx *mlx, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
		return ;
	dst = mlx->addr + (y * mlx->line_length + x * (mlx->bit_per_pixel / 8));
	*(unsigned int *)dst = color;
}