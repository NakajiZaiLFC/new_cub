/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_closure_validation.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 20:28:07 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 20:28:08 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	validate_map_closure(t_game *game)
{
	bool	**visited;
	int		player_x;
	int		player_y;
	int		result;

	if (!(game->player.x >= 0 && game->player.y >= 0))
	{
		printf(ERROR_PLAYER_NOT_FOUND);
		return (0);
	}
	player_x = (int)game->player.x;
	player_y = (int)game->player.y;
	visited = create_visited_array(game->map.height, game->map.width);
	if (!visited)
	{
		printf(ERROR_VISITED_ARRAY);
		return (0);
	}
	result = dfs_check_closure(game, visited, player_x, player_y);
	free_visited_array(visited, game->map.height);
	return (result);
}

bool	**create_visited_array(int height, int width)
{
	bool	**visited;
	int		i;

	visited = (bool **)malloc(sizeof(bool *) * height);
	if (!visited)
		return (NULL);
	i = 0;
	while (i < height)
	{
		visited[i] = (bool *)calloc(width, sizeof(bool));
		if (!visited[i])
		{
			while (--i >= 0)
				free(visited[i]);
			free(visited);
			return (NULL);
		}
		i++;
	}
	return (visited);
}

void	free_visited_array(bool **visited, int height)
{
	int	i;

	if (!visited)
		return ;
	i = 0;
	while (i < height)
	{
		free(visited[i]);
		i++;
	}
	free(visited);
}

int	dfs_check_closure(t_game *game, bool **visited, int x, int y)
{
	const int	*dx;
	const int	*dy;
	t_dfs_data	data;

	get_direction_offsets(&dx, &dy);
	visited[y][x] = true;
	data.i = 0;
	while (data.i < 4)
	{
		data.new_x = x + dx[data.i];
		data.new_y = y + dy[data.i];
		if (!is_position_valid_and_walkable(game, data.new_x, data.new_y,
				&data.cell))
			return (print_error_message(ERROR_OUT_OF_BOUNDS), 0);
		if (should_skip_visited_cell(visited, &data))
			continue ;
		if (!process_dfs_cell(game, visited, &data))
			return (0);
		data.i++;
	}
	return (1);
}
