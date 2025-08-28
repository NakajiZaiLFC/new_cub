CC = cc
CFLAGS = -Wall -Wextra -Werror
UNAME_S := $(shell uname -s)

LINUX_URL = https://cdn.intra.42.fr/document/document/38161/minilibx-linux.tgz
DARWIN_URL = https://cdn.intra.42.fr/document/document/38160/minilibx_macos_metal.tgz
LINUX_FILE = minilibx-linux.tgz
DARWIN_FILE = minilibx_macos_metal.tgz

INCLUDES = -Iincludes -Iminilibx -Ilibfts/libft -Ilibfts/gnl

SRC_FILES =	src/main.c \
			src/init/validate.c \
			src/init/map_init.c \
			src/init/color_init.c \
			src/init/buffer_init.c \
			src/init/player_direction.c \
			src/utils/error_handling.c \
			src/utils/util_minilibx.c \
			src/utils/main_loop.c \
			src/utils/dfs_utils.c \
			src/free/free.c \
			src/draw/calc.c \
			src/draw/draw.c \
			src/raycast/ray_init.c \
			src/raycast/dda.c \
			src/texture/texture_utils.c \
			src/texture/texture_loader.c \
			src/movement/collision.c \
			src/movement/player_movement.c \
			src/rotation/player_rotation.c \
			src/game/wall_drawing.c \
			src/game/key_handlers.c \
			src/parser/get_file_contents.c \
			src/parser/map_buffer.c \
			src/parser/map_closure_validation.c \
			src/parser/parse_header.c \
			src/parser/parse_map.c \
			src/parser/parse_utils.c \
			src/parser/set_color_line.c \
			src/parser/set_map_grid.c \
			src/parser/set_texture_line.c

GNL_FILES = libfts/gnl/get_next_line.c

SRCS = $(SRC_FILES) $(GNL_FILES)
OBJDIR := obj

SRC_OBJS = $(SRC_FILES:src/%.c=$(OBJDIR)/src/%.o)
GNL_OBJS = $(GNL_FILES:libfts/%.c=$(OBJDIR)/libfts/%.o)
OBJS = $(SRC_OBJS) $(GNL_OBJS)

LIBFTS = libfts/libft/libft.a

ifeq ($(UNAME_S),Linux)
	MLX_FLAGS = -Lminilibx -lmlx -lXext -lX11 -lm
else ifeq ($(UNAME_S),Darwin)
	MLX_FLAGS = -Lminilibx -lmlx -framework OpenGL -framework AppKit
endif

NAME = cub3D

all: $(NAME)

$(NAME): minilibx/libmlx.a $(OBJS) $(LIBFTS)
	@$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBFTS) $(MLX_FLAGS)

$(OBJDIR)/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJDIR)/libfts/%.o: libfts/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFTS):
	@make -C libfts/libft

minilibx/libmlx.a:
	@if [ ! -d minilibx ]; then \
		echo "MinilibXをセットアップしています..."; \
		if [ "$(UNAME_S)" = "Linux" ]; then \
			curl -s -o $(LINUX_FILE) $(LINUX_URL) && \
			tar -xzf $(LINUX_FILE) && \
			if [ -d minilibx-linux ]; then \
				mv minilibx-linux minilibx; \
			elif [ -d mlx ]; then \
				mv mlx minilibx; \
			else \
				echo "エラー: 解凍されたディレクトリが見つかりません"; \
				exit 1; \
			fi && \
			rm -f $(LINUX_FILE); \
		elif [ "$(UNAME_S)" = "Darwin" ]; then \
			curl -s -o $(DARWIN_FILE) $(DARWIN_URL) && \
			tar -xzf $(DARWIN_FILE) && \
			if [ -d minilibx_macos ]; then \
				mv minilibx_macos minilibx; \
			elif [ -d mlx ]; then \
				mv mlx minilibx; \
			else \
				echo "エラー: 解凍されたディレクトリが見つかりません"; \
				exit 1; \
			fi && \
			rm -f $(DARWIN_FILE); \
		else \
			echo "エラー: サポートされていないOS $(UNAME_S)"; \
			exit 1; \
		fi; \
	fi
	@if [ ! -f minilibx/libmlx.a ]; then \
		cd minilibx && make; \
	fi

clean:
	@rm -rf $(OBJDIR)
	@make -C libfts/libft fclean

fclean: clean
	@rm -f $(NAME)
	@make -C libfts/libft fclean

re: fclean all


.PHONY: all clean fclean re distclean