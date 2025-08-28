/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/06 02:12:00 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_boundary(t_game *game, double x, double y, double buffer)
{
	if (x < buffer || y < buffer)
		return (0);
	if (x >= game->map.width - buffer)
		return (0);
	if (y >= game->map.height - buffer)
		return (0);
	return (1);
}

static int	check_wall_collision(t_game *game, double x, double y,
		double buffer)
{
	if (game->map.grid[(int)(y - buffer)][(int)(x - buffer)] != 0)
		return (0);
	if (game->map.grid[(int)(y - buffer)][(int)(x + buffer)] != 0)
		return (0);
	if (game->map.grid[(int)(y + buffer)][(int)(x - buffer)] != 0)
		return (0);
	if (game->map.grid[(int)(y + buffer)][(int)(x + buffer)] != 0)
		return (0);
	if (game->map.grid[(int)y][(int)x] != 0)
		return (0);
	return (1);
}

int	is_position_valid(t_game *game, double x, double y)
{
	double	buffer;

	buffer = COLLISION_BUFFER;
	if (!check_boundary(game, x, y, buffer))
		return (0);
	if (!check_wall_collision(game, x, y, buffer))
		return (0);
	return (1);
}
