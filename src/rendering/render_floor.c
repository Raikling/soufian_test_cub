#include "../../include/cub3d.h"

void	render_floor(t_game *game)
{
	int	x;
	int	y;

	y = SCREEN_HEIGHT / 2;
	while (y < SCREEN_HEIGHT)
	{
		x = 0;
		while (x < SCREEN_WIDTH)
		{
			put_pixel(&game->mlx, x, y, game->data.floor_color);
			x++;
		}
		y++;
	}
}