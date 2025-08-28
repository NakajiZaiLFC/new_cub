/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_drawing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 13:35:48 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	calculate_draw_bounds(t_ray *ray, int *draw_start, int *draw_end)
{
	int	line_height;

	if (ray->wall_dist < MIN_WALL_DIST)
		ray->wall_dist = MIN_WALL_DIST;
	line_height = (int)(WINDOW_HEIGHT / ray->wall_dist);
	if (line_height > WINDOW_HEIGHT * 4)
		line_height = WINDOW_HEIGHT * 4;
	*draw_start = -line_height / 2 + WINDOW_HEIGHT / 2;
	if (*draw_start < 0)
		*draw_start = 0;
	*draw_end = line_height / 2 + WINDOW_HEIGHT / 2;
	if (*draw_end >= WINDOW_HEIGHT)
		*draw_end = WINDOW_HEIGHT - 1;
}

static int	calculate_tex_x(t_game *game, t_ray *ray)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = game->player.y + ray->wall_dist * ray->dir_y;
	else
		wall_x = game->player.x + ray->wall_dist * ray->dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * (double)TEXTURE_SIZE);
	if (ray->side == 0 && ray->dir_x > 0)
		tex_x = TEXTURE_SIZE - tex_x - 1;
	if (ray->side == 1 && ray->dir_y < 0)
		tex_x = TEXTURE_SIZE - tex_x - 1;
	return (tex_x);
}

static void	draw_wall_column(t_game *game, t_ray *ray, int x, int line_height)
{
	t_wall_draw	draw;

	calculate_draw_bounds(ray, &draw.draw_start, &draw.draw_end);
	draw.tex_x = calculate_tex_x(game, ray);
	draw.step = 1.0 * TEXTURE_SIZE / line_height;
	draw.tex_pos = (draw.draw_start - WINDOW_HEIGHT / 2 + line_height / 2)
		* draw.step;
	while (draw.draw_start <= draw.draw_end)
	{
		draw.tex_y = (int)draw.tex_pos & (TEXTURE_SIZE - 1);
		draw.tex_pos += draw.step;
		draw.color = get_texture_color(game, ray, draw.tex_x, draw.tex_y);
		put_pixel_to_buffer(game, x, draw.draw_start, draw.color);
		draw.draw_start++;
	}
}

void	draw_wall(t_game *game, t_ray *ray, int x)
{
	int	line_height;

	if (ray->wall_dist < MIN_WALL_DIST)
		ray->wall_dist = MIN_WALL_DIST;
	line_height = (int)(WINDOW_HEIGHT / ray->wall_dist);
	if (line_height > WINDOW_HEIGHT * 4)
		line_height = WINDOW_HEIGHT * 4;
	draw_wall_column(game, ray, x, line_height);
}
