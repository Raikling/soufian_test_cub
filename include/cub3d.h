#ifndef CUB3D_H 
# define CUB3D_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>
# include <stdio.h>
# include <mlx.h>

//2560x1440
# define MAP_WIDTH 100
# define MAP_HEIGHT 100
# define SCREEN_WIDTH 2560
# define SCREEN_HEIGHT 1440
# define FOV 0.66

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363


typedef struct s_parse_state
{
	int		map_started;
	int		row;
}	t_parse_state;

typedef struct s_data
{
	char	*north_texture_path;
	char	*south_texture_path;
	char	*west_texture_path;
	char	*east_texture_path;
	int		floor_color;
	int		ceiling_color;
	int		map[MAP_HEIGHT][MAP_WIDTH];
	int		map_width;
	int		map_height;
	int		player_start_x;
	int		player_start_y;
	char	player_start_direction;
	int		player_found;
}	t_data;

typedef struct s_player
{
	double x;
	double y;
	double dir_x;
	double dir_y;
	double plane_x;
	double plane_y;
}	t_player;

typedef struct s_mlx
{
	void *mlx;
	void *win;
	void *img;
	char *addr;
	int bit_per_pixel;
	int line_length;
	int endian;
}	t_mlx;

typedef struct s_texture
{
	void *north;
	void *south;
	void *east;
	void *west;
	char *n_addr;
	char *s_addr;
	char *e_addr;
	char *w_addr;
	int width;
	int height;
	int bpp;
	int line_len;
	int endian;
}	t_texture;

typedef struct s_game
{
	t_data data;
	t_player player;
	t_mlx mlx;
	t_texture texture;
}	t_game;

typedef struct s_ray
{
	double	perp_wall_dist;
	int		side;
	int		map_x;
	int		map_y;
	double	wall_x;
}	t_ray;

typedef struct s_dda
{
	double	ray_pos_x;
	double	ray_pos_y;
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	side_dist_x;
	double	side_dist_y;
	int		step_x;
	int		step_y;
	int		side;
}	t_dda;

typedef struct s_texinfo
{
	int		tex_x;
	int		tex_y;
	double	step;
	double	tex_pos;
	int		line_h;
	int		draw_start;
	int		draw_end;
	char	*tex_addr;
}	t_texinfo;

//PARSING - INIT & CLEANUP
void	init_data(t_data *data);
void	cleanup_data(t_data *data);


//PARSING - FETCH & PARSE
int		fetch_lines(char *file, t_data *data);
int		get_metadata(char *line, t_data *data);
int		handle_texture(t_data *data, char **tokens);
int		parse_map_line(char *line, t_data *data, int row);
int		parse_map_block(char **lines, t_data *data);

//PARSING - VALIDATION
int		validate_metadata(t_data *data);
int		validate_metadata_format(char **tokens, char *line);
int		validate_map(t_data *data);
int		check_closed_walls(t_data *data);

//PARSING - COLORS
int		get_color(char *s);
int		validate_rgb(int r, int g, int b);
int		rgb_to_int(int r, int g, int b);

//PARSING - HELPERS
int		check_file(char *file, char *ext);
int		is_map_line(char *line);
int		is_empty_line(char *line);
int		check_newline(char *s);
char	**sanitize(char **string);

//UTILS - STRING
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
char	*ft_strchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
int		ft_atoi(const char *nptr);
int		ft_isdigit(int c);
int		ft_isspace(int c);
char	**ft_split(const char *s, char c);

//UTILS - MEMORY
void	ft_bzero(void *s, size_t n);
void	*ft_calloc(size_t count, size_t size);
void	ft_free(char **arr, int n);

//UTILS - ERROR & GNL
void	print_error(char *message);
char	*get_next_line(int fd);

//GRAPHIC - MLX
int		init_mlx(t_game *game);
void	cleanup_mlx(t_game *game);
void	put_pixel(t_mlx *mlx, int x, int y, int color);

//PLAYER - MOVEMENT
int		check_collision(t_game *game, double x, double y);
void	move_forward(t_game *game);
void	move_backward(t_game *game);
void	move_left(t_game *game);
void	move_right(t_game *game);

//PLAYER - ROTATION
void	rotate_left(t_game *game);
void	rotate_right(t_game *game);

//EVENTS
int		handle_keypress(int keycode, t_game *game);
int		handle_close(t_game *game);
int		main_loop(t_game *game);

//GAME
void	init_player(t_game *game);
int		init_game(t_game *game, char *file);
void	render_frame(t_game *game);

//RAY-CASTING
t_ray	cast_single_ray(t_game *game, double ray_dir_x, double ray_dir_y);
void	cast_rays(t_game *game);
int		get_texture_color(t_texture *tex, char *addr, int x, int y);
char	*get_texture_addr(t_game *game, t_ray *ray);
int		calc_tex_x(t_game *game, t_ray *ray);
int		calculate_wall_height(double perp_wall_dist);
void	calculate_draw_bounds(int line_height, int *draw_start, int *draw_end);

//RENDERING
void	render_ceiling(t_game *game);
void	render_floor(t_game *game);
void	render_textured_walls(t_game *game);
int		init_textures(t_game *game);
int		load_all_textures(t_game *game);
void	destroy_textures(t_game *game);

#endif