/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 00:13:15 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	step_ray_x(t_ray *ray)
{
	ray->side_x += ray->delta_x;
	ray->map_x += ray->step_x;
	ray->side = 0;
}

static void	step_ray_y(t_ray *ray)
{
	ray->side_y += ray->delta_y;
	ray->map_y += ray->step_y;
	ray->side = 1;
}

static void	calculate_wall_distance(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
		ray->wall_dist = (ray->map_x - game->player.x + (1 - ray->step_x) / 2)
			/ ray->dir_x;
	else
		ray->wall_dist = (ray->map_y - game->player.y + (1 - ray->step_y) / 2)
			/ ray->dir_y;
}

void	perform_dda(t_game *game, t_ray *ray)
{
	while (ray->hit == 0)
	{
		if (ray->side_x < ray->side_y)
			step_ray_x(ray);
		else
			step_ray_y(ray);
		if (ray->map_y < 0 || ray->map_y >= game->map.height || ray->map_x < 0
			|| ray->map_x >= game->map.width)
		{
			ray->hit = 1;
			break ;
		}
		if (game->map.grid[ray->map_y][ray->map_x] > 0)
			ray->hit = 1;
	}
	calculate_wall_distance(game, ray);
}
