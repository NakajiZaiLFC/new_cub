/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 03:03:17 by msawada           #+#    #+#             */
/*   Updated: 2025/08/28 19:12:21 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_player_position(char *buf)
{
	int	flag;

	flag = 0;
	while (*buf)
	{
		if (flag == 1 && (*buf == 'N' || *buf == 'S' || *buf == 'E'
				|| *buf == 'W'))
		{
			print_error_message(ERROR_MULTI_PLAYER);
			return (0);
		}
		if (*buf == 'N' || *buf == 'S' || *buf == 'E' || *buf == 'W')
			flag = 1;
		buf++;
	}
	if (flag == 0)
	{
		print_error_message(ERROR_NO_PLAYER);
		return (0);
	}
	return (1);
}

static int	process_map_line(char *line)
{
	if (is_empty_line(line))
		return (1);
	if (!is_map_line(line))
	{
		print_error_message(ERROR_MAP_VALIDATION);
		return (0);
	}
	return (1);
}

int	read_map_lines(int fd, char **buf, int *max_width, int *max_height)
{
	char	*line;

	line = get_next_line(fd);
	while (line != NULL)
	{
		if (!process_map_line(line))
			return (free(line), 0);
		if (!append_line(buf, &line, max_width, max_height))
			return (free(line), 0);
		line = get_next_line(fd);
	}
	return (1);
}

int	read_map_to_buffer(int fd, t_game *game, char **line, char **buf)
{
	int	max_width;
	int	max_height;

	max_width = 0;
	max_height = 0;
	if (!append_line(buf, line, &max_width, &max_height))
		return (0);
	if (!read_map_lines(fd, buf, &max_width, &max_height))
		return (free(*line), 0);
	if (!validate_map_size(max_width, max_height))
		return (free(*line), 0);
	game->map.width = max_width;
	game->map.height = max_height;
	return (max_height > 0);
}

int	parse_map_grid_data(int fd, t_game *game, char **line)
{
	char	*buf;

	buf = NULL;
	if (!read_map_to_buffer(fd, game, line, &buf))
		return (free(buf), free(*line), 0);
	if (!check_player_position(buf))
		return (free(buf), free(*line), 0);
	if (!set_map_grid_from_buffer(buf, game))
		return (free(buf), free(*line), 0);
	if (!validate_map_closure(game))
		return (print_error_message(ERROR_MAP_VALIDATION), free(buf),
			free(*line), 0);
	free(buf);
	return (1);
}
