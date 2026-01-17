#include "../include/cub3d.h"

static int	check_horizontal_walls(t_data *data)
{
	int	x;

	x = 0;
	while (x < data->map_width)
	{
		if (data->map[0][x] != 1)
			return (print_error("Top border not completely closed"), 0);
		if (data->map[data->map_height - 1][x] != 1)
			return (print_error("Bottom border not completely closed"), 0);
		x++;
	}
	return (1);
}

static int	check_vertical_walls(t_data *data)
{
	int	y;

	y = 0;
	while (y < data->map_height)
	{
		if (data->map[y][0] != 1)
			return (print_error("Left border not completely closed"), 0);
		if (data->map[y][data->map_width - 1] != 1)
			return (print_error("Right border not completely closed"), 0);
		y++;
	}
	return (1);
}

int	check_closed_walls(t_data *data)
{
	if (!check_horizontal_walls(data))
		return (0);
	if (!check_vertical_walls(data))
		return (0);
	return (1);
}
