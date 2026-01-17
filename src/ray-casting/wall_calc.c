#include "../../include/cub3d.h"

int	calculate_wall_height(double perp_wall_dist)
{
	return ((int)(SCREEN_HEIGHT / perp_wall_dist));
}

void	calculate_draw_bounds(int line_height, int *draw_start, int *draw_end)
{
	*draw_start = -line_height / 2 + SCREEN_HEIGHT / 2;
	if (*draw_start < 0)
		*draw_start = 0;
	*draw_end = line_height / 2 + SCREEN_HEIGHT / 2;
	if (*draw_end >= SCREEN_HEIGHT)
		*draw_end = SCREEN_HEIGHT - 1;
}