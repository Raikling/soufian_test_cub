#include "../../include/cub3d.h"

int	handle_keypress(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		handle_close(game);
	if (keycode == KEY_W)
		move_forward(game);
	if (keycode == KEY_S)
		move_backward(game);
	if (keycode == KEY_A)
		move_left(game);
	if (keycode == KEY_D)
		move_right(game);
	if (keycode == KEY_LEFT)
		rotate_right(game);
	if (keycode == KEY_RIGHT)
		rotate_left(game);
	return (0);
}

int	handle_close(t_game *game)
{
	destroy_textures(game);
	cleanup_mlx(game);
	cleanup_data(&game->data);
	exit(0);
	return (0);
}

int	main_loop(t_game *game)
{
	render_frame(game);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.win, game->mlx.img, 0, 0);
	return (0);
}