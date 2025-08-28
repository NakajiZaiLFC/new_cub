/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/23 18:54:36 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_colors(t_game *game)
{
	game->ceiling.r = -1;
	game->ceiling.g = -1;
	game->ceiling.b = -1;
	game->ceiling.hex = -1;
	game->floor.r = -1;
	game->floor.g = -1;
	game->floor.b = -1;
	game->floor.hex = -1;
}

void	init_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		game->textures[i].path = NULL;
		game->textures[i].img = NULL;
		game->textures[i].data = NULL;
		game->textures[i].width = 0;
		game->textures[i].height = 0;
		i++;
	}
}

void	setup_sample_colors(t_game *game)
{
	int	ceiling_color_part;
	int	floor_color_part;

	game->ceiling.r = 135;
	game->ceiling.g = 206;
	game->ceiling.b = 235;
	ceiling_color_part = (game->ceiling.r << 16) | (game->ceiling.g << 8);
	game->ceiling.hex = ceiling_color_part | game->ceiling.b;
	game->floor.r = 124;
	game->floor.g = 252;
	game->floor.b = 0;
	floor_color_part = (game->floor.r << 16) | (game->floor.g << 8);
	game->floor.hex = floor_color_part | game->floor.b;
}
