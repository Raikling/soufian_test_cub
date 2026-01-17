#include "../../include/cub3d.h"

static void	calc_draw_bounds(t_ray *ray, int *bounds, int *line_height)
{
	*line_height = (int)(SCREEN_HEIGHT / ray->perp_wall_dist);
	bounds[0] = -(*line_height) / 2 + SCREEN_HEIGHT / 2;
	if (bounds[0] < 0)
		bounds[0] = 0;
	bounds[1] = (*line_height) / 2 + SCREEN_HEIGHT / 2;
	if (bounds[1] >= SCREEN_HEIGHT)
		bounds[1] = SCREEN_HEIGHT - 1;
}

static int	get_wall_color(t_ray *ray)
{
	int	color;

	if (ray->side == 0)
		color = 0xFF0000;
	else
		color = 0x880000;
	return (color);
}

static void	draw_wall_column(t_game *game, int x, int *bounds, int color)
{
	int	y;

	y = bounds[0];
	while (y <= bounds[1])
	{
		put_pixel(&game->mlx, x, y, color);
		y++;
	}
}

void	cast_rays(t_game *game)
{
	int		x;
	double	camera_x;
	double	ray_dir[2];
	t_ray	ray;
	int		bounds[2];
	int		line_height;

	x = 0;
	while (x < SCREEN_WIDTH)
	{
		camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
		ray_dir[0] = game->player.dir_x + game->player.plane_x * camera_x;
		ray_dir[1] = game->player.dir_y + game->player.plane_y * camera_x;
		ray = cast_single_ray(game, ray_dir[0], ray_dir[1]);
		calc_draw_bounds(&ray, bounds, &line_height);
		draw_wall_column(game, x, bounds, get_wall_color(&ray));
		x++;
	}
}