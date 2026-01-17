#include "../../include/cub3d.h"

static void	init_dda(t_dda *dda, t_game *game, double ray_dir_x, double ray_dir_y)
{
	dda->ray_pos_x = game->player.x;
	dda->ray_pos_y = game->player.y;
	dda->ray_dir_x = ray_dir_x;
	dda->ray_dir_y = ray_dir_y;
	dda->map_x = (int)dda->ray_pos_x;
	dda->map_y = (int)dda->ray_pos_y;
	dda->delta_dist_x = fabs(1 / ray_dir_x);
	dda->delta_dist_y = fabs(1 / ray_dir_y);
}

static void	calc_step_and_side_dist(t_dda *dda)
{
	if (dda->ray_dir_x < 0)
	{
		dda->step_x = -1;
		dda->side_dist_x = (dda->ray_pos_x - dda->map_x) * dda->delta_dist_x;
	}
	else
	{
		dda->step_x = 1;
		dda->side_dist_x = (dda->map_x + 1.0 - dda->ray_pos_x) * dda->delta_dist_x;
	}
	if (dda->ray_dir_y < 0)
	{
		dda->step_y = -1;
		dda->side_dist_y = (dda->ray_pos_y - dda->map_y) * dda->delta_dist_y;
	}
	else
	{
		dda->step_y = 1;
		dda->side_dist_y = (dda->map_y + 1.0 - dda->ray_pos_y) * dda->delta_dist_y;
	}
}

static void	perform_dda(t_dda *dda, t_game *game)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (dda->side_dist_x < dda->side_dist_y)
		{
			dda->side_dist_x += dda->delta_dist_x;
			dda->map_x += dda->step_x;
			dda->side = 0;
		}
		else
		{
			dda->side_dist_y += dda->delta_dist_y;
			dda->map_y += dda->step_y;
			dda->side = 1;
		}
		if (dda->map_x < 0 || dda->map_x >= MAP_WIDTH
			|| dda->map_y < 0 || dda->map_y >= MAP_HEIGHT)
			hit = 1;
		else if (game->data.map[dda->map_y][dda->map_x] == 1)
			hit = 1;
	}
}

static void	calc_wall_dist(t_dda *dda, t_ray *ray)
{
	if (dda->side == 0)
		ray->perp_wall_dist = (dda->map_x - dda->ray_pos_x
				+ (1 - dda->step_x) / 2) / dda->ray_dir_x;
	else
		ray->perp_wall_dist = (dda->map_y - dda->ray_pos_y
				+ (1 - dda->step_y) / 2) / dda->ray_dir_y;
	if (dda->side == 0)
		ray->wall_x = dda->ray_pos_y + ray->perp_wall_dist * dda->ray_dir_y;
	else
		ray->wall_x = dda->ray_pos_x + ray->perp_wall_dist * dda->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->side = dda->side;
	ray->map_x = dda->map_x;
	ray->map_y = dda->map_y;
}

t_ray	cast_single_ray(t_game *game, double ray_dir_x, double ray_dir_y)
{
	t_ray	ray;
	t_dda	d;

	init_dda(&d, game, ray_dir_x, ray_dir_y);
	calc_step_and_side_dist(&d);
	perform_dda(&d, game);
	calc_wall_dist(&d, &ray);
	return (ray);
}