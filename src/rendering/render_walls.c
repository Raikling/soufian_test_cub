#include "../../include/cub3d.h"

static char	*select_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->map_x > game->player.x)
			return (game->texture.w_addr);
		return (game->texture.e_addr);
	}
	if (ray->map_y > game->player.y)
		return (game->texture.n_addr);
	return (game->texture.s_addr);
}

static void	init_texture(t_game *game, t_ray *ray, t_texinfo *s, int *bounds)
{
	s->line_h = bounds[2];
	s->draw_start = bounds[0];
	s->draw_end = bounds[1];
	s->tex_x = (int)(ray->wall_x * (double)game->texture.width);
	if ((ray->side == 0 && ray->map_x < game->player.x)
		|| (ray->side == 1 && ray->map_y > game->player.y))
		s->tex_x = game->texture.width - s->tex_x - 1;
	s->tex_addr = select_wall_texture(game, ray);
	s->step = 1.0 * game->texture.height / s->line_h;
	s->tex_pos = (s->draw_start - SCREEN_HEIGHT / 2 + s->line_h / 2) * s->step;
}

static void	draw_textured_column(t_game *game, int x, t_texinfo *tex)
{
	int	y;
	int	color;

	y = tex->draw_start;
	while (y <= tex->draw_end)
	{
		tex->tex_y = (int)tex->tex_pos & (game->texture.height - 1);
		tex->tex_pos += tex->step;
		color = get_texture_color(&game->texture, tex->tex_addr, tex->tex_x,
				tex->tex_y);
		put_pixel(&game->mlx, x, y, color);
		y++;
	}
}

static void	calc_wall_bounds(t_ray *ray, int *bounds)
{
	bounds[2] = (int)(SCREEN_HEIGHT / ray->perp_wall_dist);
	bounds[0] = -bounds[2] / 2 + SCREEN_HEIGHT / 2;
	if (bounds[0] < 0)
		bounds[0] = 0;
	bounds[1] = bounds[2] / 2 + SCREEN_HEIGHT / 2;
	if (bounds[1] >= SCREEN_HEIGHT)
		bounds[1] = SCREEN_HEIGHT - 1;
}

void	render_textured_walls(t_game *game)
{
	int			x;
	double		camera_x;
	t_ray		ray;
	int			bounds[3];
	t_texinfo	tex;

	x = 0;
	while (x < SCREEN_WIDTH)
	{
		camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
		ray = cast_single_ray(game, game->player.dir_x + game->player.plane_x * camera_x,
				game->player.dir_y + game->player.plane_y * camera_x);
		calc_wall_bounds(&ray, bounds);
		init_texture(game, &ray, &tex, bounds);
		draw_textured_column(game, x, &tex);
		x++;
	}
}