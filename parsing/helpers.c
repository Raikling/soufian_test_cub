#include "../include/cub3d.h"

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int	check_file(char *file, char *ext)
{
	int	fd;
	int	len;

	if (!file || !ext)
		return (0);
	len = ft_strlen(file);
	if (len < 4 || ft_strncmp(file + len - 4, ext, 4) != 0)
		return (print_error("Invalid extension"), 0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (print_error("File can't be opened"), 0);
	close(fd);
	return (1);
}
