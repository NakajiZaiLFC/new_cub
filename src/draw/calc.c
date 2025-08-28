/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 02:16:58 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	deg_to_rad(double degrees)
{
	return (degrees * M_PI / 180.0);
}

double	get_fov_plane_length(void)
{
	return (tan(deg_to_rad(FOV_DEGREES / 2.0)));
}

void	cast_floor_ceiling(t_game *game)
{
	int	x;
	int	y;

	y = WINDOW_HEIGHT / 2 + 1;
	while (y < WINDOW_HEIGHT)
	{
		x = 0;
		while (x < WINDOW_WIDTH)
		{
			game->buf[y][x] = game->floor.hex;
			game->buf[WINDOW_HEIGHT - y - 1][x] = game->ceiling.hex;
			x++;
		}
		y++;
	}
}

void	clear_buffer(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < WINDOW_HEIGHT)
	{
		x = 0;
		while (x < WINDOW_WIDTH)
		{
			game->buf[y][x] = 0x000000;
			x++;
		}
		y++;
	}
}

void	render_xmp_texture_frame(t_game *game)
{
	clear_buffer(game);
	cast_floor_ceiling(game);
}
