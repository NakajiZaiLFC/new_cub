/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/06 02:12:10 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	rotate_direction(t_game *game, double angle)
{
	double	old_dir_x;

	old_dir_x = game->player.dir_x;
	game->player.dir_x = game->player.dir_x * cos(angle) - game->player.dir_y
		* sin(angle);
	game->player.dir_y = old_dir_x * sin(angle) + game->player.dir_y
		* cos(angle);
}

static void	rotate_plane(t_game *game, double angle)
{
	double	old_plane_x;

	old_plane_x = game->player.plane_x;
	game->player.plane_x = game->player.plane_x * cos(angle)
		- game->player.plane_y * sin(angle);
	game->player.plane_y = old_plane_x * sin(angle) + game->player.plane_y
		* cos(angle);
}

static void	rotate_left(t_game *game)
{
	rotate_direction(game, -ROT_SPEED);
	rotate_plane(game, -ROT_SPEED);
}

static void	rotate_right(t_game *game)
{
	rotate_direction(game, ROT_SPEED);
	rotate_plane(game, ROT_SPEED);
}

void	update_rotation(t_game *game)
{
	if (game->keys.left)
		rotate_left(game);
	if (game->keys.right)
		rotate_right(game);
}
