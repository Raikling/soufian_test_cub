#include "../../include/cub3d.h"

static void	set_player_dir_ns(t_game *game)
{
	if (game->data.player_start_direction == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
		game->player.plane_x = 0.66;
		game->player.plane_y = 0;
	}
	else
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
		game->player.plane_x = -0.66;
		game->player.plane_y = 0;
	}
}

static void	set_player_dir_ew(t_game *game)
{
	if (game->data.player_start_direction == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = 0.66;
	}
	else
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = -0.66;
	}
}

void	init_player(t_game *game)
{
	game->player.x = (double)game->data.player_start_x + 0.5;
	game->player.y = (double)game->data.player_start_y + 0.5;
	if (game->data.player_start_direction == 'N'
		|| game->data.player_start_direction == 'S')
		set_player_dir_ns(game);
	else
		set_player_dir_ew(game);
}

int	init_game(t_game *game, char *file)
{
	ft_bzero(game, sizeof(t_game));
	init_data(&game->data);
	if (!fetch_lines(file, &game->data))
		return (cleanup_data(&game->data), 0);
	if (!init_mlx(game))
		return (print_error("Failed to initialize MLX"),
			cleanup_data(&game->data), 0);
	if (!load_all_textures(game))
		return (print_error("Failed to load textures"),
			destroy_textures(game), cleanup_mlx(game), cleanup_data(&game->data), 0);
	return (1);
}

void	render_frame(t_game *game)
{
	render_ceiling(game);
	render_floor(game);
	render_textured_walls(game);
}