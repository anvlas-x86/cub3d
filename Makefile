CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -I$(MLX_DIR) -I./src/raycaster -I./libft
LIBS = -L$(MLX_DIR) -lmlx -lX11 -lXext -lm -L./libft -lft

MLX_DIR = ./minilibx-linux
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_REPO = https://github.com/42Paris/minilibx-linux.git

LIBFT_DIR = ./libft
LIBFT_LIB = $(LIBFT_DIR)/libft.a
LIBFT_REPO = https://github.com/ArtemDanilov/Libft.git

TARGET = cub3D
SRC = main.c \
	  src/raycaster/mouse_center.c \
	  src/raycaster/player_movement.c \
	  src/raycaster/raycaster_casting.c \
	  src/raycaster/raycaster_rays.c \
	  src/raycaster/raycaster_render.c \
	  src/raycaster/raycaster_textures.c \
	  src/raycaster/raycaster_player.c \
	  src/raycaster/raycaster_keys.c \
	  src/raycaster/raycaster_mini.c \
	  src/raycaster/raycaster_render_tex.c \
	  src/raycaster/raycaster_utils.c \
	  src/parsing/gnl.c \
      src/parsing/parsing.c \
      src/parsing/map.c \
      src/parsing/free_mem.c \
      src/parsing/textures.c \
      src/parsing/utilities.c \
      src/parsing/validation.c \
      src/parsing/validation_rules/is_map.c \
      src/parsing/validation_rules/is_file_exist.c \
      src/parsing/validation_rules/is_file_valid.c \
      src/parsing/validation_rules/is_argument_provided.c \
      src/parsing/validation_rules/is_map_valid.c \
      src/parsing/validation_rules/is_single_player.c \
      src/parsing/validation_rules/is_map_too_small.c \
      src/parsing/validation_rules/is_texture_path_valid.c \

all: $(LIBFT_LIB) $(MLX_LIB) $(TARGET)

$(LIBFT_LIB):
	@if [ ! -d "$(LIBFT_DIR)" ]; then \
		echo "Cloning Libft..."; \
		git clone $(LIBFT_REPO) $(LIBFT_DIR); \
	fi
	@$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	@if [ ! -d "$(MLX_DIR)" ]; then \
		echo "Cloning MiniLibX..."; \
		git clone $(MLX_REPO) $(MLX_DIR); \
	fi
	@if [ ! -f "$@" ]; then \
		echo "Building MiniLibX..."; \
		$(MAKE) -C $(MLX_DIR); \
	fi

$(TARGET): $(LIBFT_LIB) $(MLX_LIB) $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(MLX_LIB) $(LIBS)

clean:
	rm -f $(TARGET)
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) -C $(LIBFT_DIR) clean; fi

fclean: clean
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) -C $(LIBFT_DIR) fclean; fi

re: fclean all
