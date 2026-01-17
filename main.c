#include "include/cub3d.h"

static void	start_game(t_game *game)
{
	init_player(game);
	mlx_hook(game->mlx.win, 2, 1L << 0, handle_keypress, game);
	mlx_hook(game->mlx.win, 17, 0, handle_close, game);
	mlx_loop_hook(game->mlx.mlx, main_loop, game);
	mlx_loop(game->mlx.mlx);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (printf("Usage: %s <map.cub>\n", argv[0]), 1);
	if (!init_game(&game, argv[1]))
		return (1);
	start_game(&game);
	return (0);
}