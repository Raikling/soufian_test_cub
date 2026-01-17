NAME		= cub3d
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -g
MLX_DIR		= minilibx-linux
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
MLX_INC		= -I$(MLX_DIR)
SRCS		= main.c \
			  src/game/game_init.c \
			  src/graphic/mlx_init.c \
			  src/graphic/mlx_events.c \
			  src/player/player_move.c \
			  src/player/player_rotate.c \
			  src/ray-casting/dda.c \
			  src/ray-casting/raycast.c \
			  src/ray-casting/texture_map.c \
			  src/ray-casting/wall_calc.c \
			  src/rendering/render_ceiling.c \
			  src/rendering/render_floor.c \
			  src/rendering/render_walls.c \
			  src/rendering/textures.c \
			  parsing/init_data.c \
			  parsing/fetch_lines.c \
			  parsing/parse_metadata.c \
			  parsing/parse_metadata_utils.c \
			  parsing/parse_colors.c \
			  parsing/parse_map.c \
			  parsing/parse_map_utils.c \
			  parsing/validate_map.c \
			  parsing/check_wall.c \
			  parsing/check_duplicate.c \
			  parsing/helpers.c \
			  parsing/utils_error.c \
			  parsing/utils_gnl.c \
			  parsing/utils_memory.c \
			  parsing/utils_more_string.c \
			  parsing/utils_sanitize.c \
			  parsing/utils_split.c \
			  parsing/utils_string.c
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	@make -C $(MLX_DIR) --no-print-directory
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)
	@echo "✅ $(NAME) compiled successfully!"

%.o: %.c
	$(CC) $(CFLAGS) $(MLX_INC) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)
	@echo "🚮 $(NAME) removed"

re: fclean all

run: $(NAME)
	./$(NAME)

.PHONY: all clean fclean re run
