/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 01:09:19 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	allocate_map_grid(t_game *game)
{
	int	i;

	game->map.width = 10;
	game->map.height = 8;
	game->map.grid = malloc(sizeof(int *) * game->map.height);
	if (!game->map.grid)
		return ;
	i = 0;
	while (i < game->map.height)
	{
		game->map.grid[i] = NULL;
		i++;
	}
}

static void	set_wall_at(t_game *game, int i, int j)
{
	if (i == 0 || i == 7 || j == 0 || j == 9)
		game->map.grid[i][j] = 1;
	else if (i == 4 && j == 7)
		game->map.grid[i][j] = 1;
	else
		game->map.grid[i][j] = 0;
}

static void	fill_map_data(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		game->map.grid[i] = malloc(sizeof(int) * game->map.width);
		while (j < game->map.width)
		{
			set_wall_at(game, i, j);
			j++;
		}
		i++;
	}
}

void	set_player_position(t_game *game)
{
	game->player.x = 0;
	game->player.y = 0;
	if (game->player.init_player_direction == 'N')
	{
		set_player_direction_north(&game->player);
	}
	else if (game->player.init_player_direction == 'E')
	{
		set_player_direction_east(&game->player);
	}
	else if (game->player.init_player_direction == 'W')
	{
		set_player_direction_west(&game->player);
	}
	else if (game->player.init_player_direction == 'S')
	{
		set_player_direction_south(&game->player);
	}
}

void	setup_sample_map(t_game *game)
{
	allocate_map_grid(game);
	fill_map_data(game);
	set_player_position(game);
}
