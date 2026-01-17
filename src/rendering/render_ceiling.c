#include "../../include/cub3d.h"

void	render_ceiling(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < SCREEN_HEIGHT / 2)
	{
		x = 0;
		while (x < SCREEN_WIDTH)
		{
			put_pixel(&game->mlx, x, y, game->data.ceiling_color);
			x++;
		}
		y++;
	}
}