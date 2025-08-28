/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_direction.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 02:05:49 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_player_direction_north(t_player *player)
{
	double	plane_length;

	plane_length = get_fov_plane_length();
	player->dir_x = 0.0;
	player->dir_y = -1.0;
	player->plane_x = plane_length;
	player->plane_y = 0.0;
}

void	set_player_direction_east(t_player *player)
{
	double	plane_length;

	plane_length = get_fov_plane_length();
	player->dir_x = 1.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = plane_length;
}

void	set_player_direction_west(t_player *player)
{
	double	plane_length;

	plane_length = get_fov_plane_length();
	player->dir_x = -1.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = -plane_length;
}

void	set_player_direction_south(t_player *player)
{
	double	plane_length;

	plane_length = get_fov_plane_length();
	player->dir_x = 0.0;
	player->dir_y = 1.0;
	player->plane_x = -plane_length;
	player->plane_y = 0.0;
}
