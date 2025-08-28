/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 00:24:06 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/28 19:11:54 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "get_next_line.h"
# include "libft.h"
# include "mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define ERROR_ARGC "Error: Invalid number of arguments\n"
# define ERROR_USAGE "Usage: ./cub3D [map_file.cub]\n"
# define ERROR_EXTENSION "Error: Map file must have .cub extension\n"
# define ERROR_FILE_READ "Error: Cannot read map file\n"
# define ERROR_MAP_HEADER "Error: Invalid map file header\n"
# define ERROR_MAP_GRID "Error: Invalid map grid data\n"
# define ERROR_MAP_VALIDATION "Error: Map validation failed\n"
# define ERROR_PLAYER_SPAWN "Error: Invalid player spawn point\n"
# define ERROR_PLAYER_INIT "Error: Player initialization failed\n"
# define ERROR_RAYCAST_INIT "Error: Ray casting initialization failed\n"
# define ERROR_MLX_INIT "Error: MLX initialization failed\n"
# define ERROR_WINDOW_CREATE "Error: Window creation failed\n"
# define ERROR_FRAMEBUFFER "Error: Frame buffer creation failed\n"
# define ERROR_TEXTURE_LOAD "Error: Texture loading failed\n"
# define ERROR_EMPTY_LINE "Error: Empty line in map\n"
# define ERROR_MULTI_PLAYER "Error: Multiple players\n"
# define ERROR_NO_PLAYER "Error: No player found\n"
# define ERROR_INVALID_PREFIX "Error: Invalid prefix in .cub file\n"
# define ERROR_FLOOR "Error: Floor color missing\n"
# define ERROR_CEILING "Error: Ceiling color missing\n"
# define ERROR_COLOR_INVALID "Error: Invalid color value\n"
# define ERROR_COLOR_DUPLICATE "Error: Color already defined\n"
# define ERROR_TEXTURE_NOT_FOUND "Error: Texture file not found\n"
# define ERROR_TEXTURE_NOT_READABLE "Error: Texture file not readable\n"
# define ERROR_TEXTURE_INVALID_FORMAT "Error: Texture file must be .xpm\n"
# define ERROR_TEXTURE_DUPLICATE "Error: Texture already defined\n"
# define ERROR_TEXTURE_PATH_EMPTY "Error: Texture path is empty\n"
# define ERROR_TEXTURE_MISSING "Error: Texture %d missing\n"
# define ERROR_PLAYER_NOT_FOUND "Error: Player position not found\n"
# define ERROR_VISITED_ARRAY "Error: Failed to create visited array\n"
# define ERROR_OUT_OF_BOUNDS "Error: Map boundary validation failed\n"
# define ERROR_SPACE_IN_MAP "Error: Invalid space at position (%d, %d)\n"
# define ERROR_INVALID_CELL "Error: Invalid cell value %d\n"
# define ERROR_MAP_TOO_LARGE "Error: Map size exceeds maximum limit (100x100)\n"

# define PARSE_ERROR 0
# define PARSE_SUCCESS 1
# define PARSE_HEADER_COMPLETE 2

# define WINDOW_WIDTH 800
# define WINDOW_HEIGHT 600
# define MAX_MAP_WIDTH 100
# define MAX_MAP_HEIGHT 100
# define TEXTURE_SIZE 64
# define MOVE_SPEED 0.01
# define ROT_SPEED 0.01
# define COLLISION_BUFFER 0.4

# define RAY_COUNT 200
# define FOV_DEGREES 60.0

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_ESC 65307
# define MIN_WALL_DIST 0.1

# define WALL '1'
# define FLOOR '0'

# define EAST 0
# define WEST 1
# define SOUTH 2
# define NORTH 3

typedef struct s_texture
{
	char		*path;
	void		*img;
	char		*data;
	int			width;
	int			height;
	int			bpp;
	int			line_len;
	int			endian;
}				t_texture;

typedef struct s_player
{
	double		x;
	double		y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	char		init_player_direction;
}				t_player;

typedef struct s_map
{
	int			**grid;
	int			width;
	int			height;
}				t_map;

typedef struct s_ray
{
	double		dir_x;
	double		dir_y;
	double		delta_x;
	double		delta_y;
	double		side_x;
	double		side_y;
	double		wall_dist;
	int			map_x;
	int			map_y;
	int			step_x;
	int			step_y;
	int			hit;
	int			side;
}				t_ray;

typedef struct s_img
{
	void		*img;
	int			*data;
	int			bpp;
	int			size_l;
	int			endian;
}				t_img;

typedef struct s_mlx
{
	void		*mlx;
	void		*win;
	t_img		img;
}				t_mlx;

typedef struct s_keys
{
	int			w;
	int			a;
	int			s;
	int			d;
	int			left;
	int			right;
	int			esc;
}				t_keys;

typedef struct s_color
{
	int			r;
	int			g;
	int			b;
	int			hex;
}				t_color;

typedef struct s_game
{
	t_mlx		mlx;
	t_texture	textures[4];
	t_color		floor;
	t_color		ceiling;
	t_player	player;
	t_map		map;
	t_keys		keys;
	int			running;
	int			**buf;
}				t_game;

typedef struct s_wall_draw
{
	int			draw_start;
	int			draw_end;
	int			tex_x;
	double		step;
	double		tex_pos;
	int			tex_y;
	int			color;
}				t_wall_draw;

typedef struct s_dfs_data
{
	int			i;
	int			new_x;
	int			new_y;
	int			cell;
}				t_dfs_data;

void			print_error_message(char *str);
int				validate_command_line_arguments(int argc, char **argv);
bool			init_minilibx(t_game *game);
int				main_loop(t_game *game);
void			render_xmp_texture_frame(t_game *game);
void			clear_buffer(t_game *game);
void			cast_floor_ceiling(t_game *game);
void			free_map_grid(t_game *game);
void			free_buffer(t_game *game);
void			free_textures(t_game *game);
void			cleanup_all(t_game *game);
void			mlx_free(t_game *game);
int				interactive_key_press(int keycode, t_game *game);
int				interactive_key_release(int keycode, t_game *game);
int				close_hook(t_game *game);
void			put_buffer_to_image(t_game *game);
void			put_pixel_to_buffer(t_game *game, int x, int y, int color);
bool			setup_textures(t_game *game);
void			print_imported_data(t_game game);

void			init_ray(t_game *game, t_ray *ray, int x);
void			perform_dda(t_game *game, t_ray *ray);
int				get_texture_color(t_game *game, t_ray *ray, int tex_x,
					int tex_y);
int				is_position_valid(t_game *game, double x, double y);
void			update_movement(t_game *game);
void			update_rotation(t_game *game);
void			draw_wall(t_game *game, t_ray *ray, int x);
void			setup_sample_map(t_game *game);
void			setup_sample_colors(t_game *game);
void			set_player_position(t_game *game);
bool			init_buffer(t_game *game);

void			set_player_direction_north(t_player *player);
void			set_player_direction_east(t_player *player);
void			set_player_direction_west(t_player *player);
void			set_player_direction_south(t_player *player);

int				parse_map_file(char *map_file_path, t_game *game);
int				parse_file_header(int fd, t_game *game, char **line);
int				parse_map_grid_data(int fd, t_game *game, char **line);
int				check_header_complete(t_game *game);
int				parse_header_line(char *line, t_game *game);
int				has_prefix(const char *line, const char *prefix);
int				is_map_line(char *line);
int				is_empty_line(char *line);
int				is_space_char(char c);
int				parse_texture_line(char *line, t_texture *dst);
int				parse_color_line(char *line, t_color *dst);

int				set_map_grid_from_buffer(const char *buf, t_game *game);
int				append_line(char **buf, char **line, int *max_width,
					int *max_height);

int				validate_map_closure(t_game *game);
bool			**create_visited_array(int height, int width);
void			free_visited_array(bool **visited, int height);
int				dfs_check_closure(t_game *game, bool **visited, int x, int y);

int				process_dfs_cell(t_game *game, bool **visited,
					t_dfs_data *data);
void			get_direction_offsets(const int **dx, const int **dy);
int				is_position_valid_and_walkable(t_game *game, int x, int y,
					int *cell);
int				should_skip_visited_cell(bool **visited, t_dfs_data *data);

void			init_colors(t_game *game);
void			init_textures(t_game *game);
double			get_fov_plane_length(void);

int				validate_map_size(int width, int height);

#endif
