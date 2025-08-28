/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dfs_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 20:29:02 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	process_dfs_cell(t_game *game, bool **visited, t_dfs_data *data)
{
	if (data->cell == 0)
	{
		if (!dfs_check_closure(game, visited, data->new_x, data->new_y))
			return (0);
	}
	else if (data->cell == -1)
		return (printf(ERROR_SPACE_IN_MAP, data->new_x, data->new_y), 0);
	else if (data->cell != 1)
		return (printf(ERROR_INVALID_CELL, data->cell), 0);
	return (1);
}

void	get_direction_offsets(const int **dx, const int **dy)
{
	static const int	direction_x[] = {-1, 0, 0, 1};
	static const int	direction_y[] = {0, -1, 1, 0};

	*dx = direction_x;
	*dy = direction_y;
}

int	is_position_valid_and_walkable(t_game *game, int x, int y, int *cell)
{
	if (!(x >= 0 && x < game->map.width && y >= 0 && y < game->map.height))
		return (0);
	*cell = game->map.grid[y][x];
	return (1);
}

int	should_skip_visited_cell(bool **visited, t_dfs_data *data)
{
	if (visited[data->new_y][data->new_x])
	{
		data->i++;
		return (1);
	}
	return (0);
}
