/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 15:28:26 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 02:16:59 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	calc(t_game *game)
{
	int		ray_index;
	int		screen_x;
	int		pixels_per_ray;
	t_ray	ray;

	clear_buffer(game);
	cast_floor_ceiling(game);
	pixels_per_ray = WINDOW_WIDTH / RAY_COUNT;
	ray_index = 0;
	while (ray_index < RAY_COUNT)
	{
		init_ray(game, &ray, ray_index);
		perform_dda(game, &ray);
		screen_x = 0;
		while (screen_x < pixels_per_ray)
		{
			draw_wall(game, &ray, ray_index * pixels_per_ray + screen_x);
			screen_x++;
		}
		ray_index++;
	}
}

static void	draw(t_game *game)
{
	put_buffer_to_image(game);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.win, game->mlx.img.img, 0,
		0);
}

static void	key_update(t_game *game)
{
	update_movement(game);
	update_rotation(game);
}

int	main_loop(t_game *game)
{
	calc(game);
	draw(game);
	key_update(game);
	return (0);
}
