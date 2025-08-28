/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_map_grid.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 20:10:00 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 00:26:08 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	allocate_map_grid(t_game *game)
{
	int	i;

	game->map.grid = (int **)malloc(sizeof(int *) * game->map.height);
	if (game->map.grid == NULL)
		return (0);
	i = 0;
	while (i < game->map.height)
	{
		game->map.grid[i] = (int *)malloc(sizeof(int) * game->map.width);
		if (game->map.grid[i] == NULL)
		{
			while (i-- > 0)
				free(game->map.grid[i]);
			free(game->map.grid);
			game->map.grid = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

void	parse_map_grid_row(const char **buf, t_game *game, int i)
{
	int	j;

	j = 0;
	while (j < game->map.width && **buf != '\0' && **buf != '\n')
	{
		if (**buf == 'N' || **buf == 'S' || **buf == 'E' || **buf == 'W')
		{
			game->player.x = j + 0.5;
			game->player.y = i + 0.5;
			game->player.init_player_direction = **buf;
			game->map.grid[i][j] = 0;
		}
		else if (**buf == ' ')
			game->map.grid[i][j] = -1;
		else
			game->map.grid[i][j] = (**buf - '0');
		(*buf)++;
		j++;
	}
	while (j < game->map.width)
	{
		game->map.grid[i][j] = -1;
		j++;
	}
}

int	set_map_grid_from_buffer(const char *buf, t_game *game)
{
	int	i;

	if (!allocate_map_grid(game))
		return (0);
	i = 0;
	while (i < game->map.height)
	{
		parse_map_grid_row(&buf, game, i);
		if (*buf == '\n')
			buf++;
		i++;
	}
	return (1);
}
