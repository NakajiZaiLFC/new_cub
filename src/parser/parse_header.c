/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_header.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 00:29:04 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 19:57:15 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	has_prefix(const char *line, const char *prefix)
{
	int	i;

	i = 0;
	if (!line || !prefix)
		return (0);
	while (is_space_char(*line) && *line)
		line++;
	while (prefix[i] && *line)
	{
		if (*line != prefix[i])
			return (0);
		i++;
		line++;
	}
	return (is_space_char(*line) || *line == '\0');
}

int	parse_header_line(char *line, t_game *game)
{
	if (is_empty_line(line))
		return (1);
	else if (has_prefix(line, "EA"))
		return (parse_texture_line(line + 2, &game->textures[EAST]));
	else if (has_prefix(line, "WE"))
		return (parse_texture_line(line + 2, &game->textures[WEST]));
	else if (has_prefix(line, "SO"))
		return (parse_texture_line(line + 2, &game->textures[SOUTH]));
	else if (has_prefix(line, "NO"))
		return (parse_texture_line(line + 2, &game->textures[NORTH]));
	else if (has_prefix(line, "F"))
		return (parse_color_line(line + 1, &game->floor));
	else if (has_prefix(line, "C"))
		return (parse_color_line(line + 1, &game->ceiling));
	else
		return (print_error_message(ERROR_INVALID_PREFIX), 0);
}

int	check_header_complete(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].path == NULL)
		{
			printf(ERROR_TEXTURE_MISSING, i);
			return (0);
		}
		i++;
	}
	if (game->floor.r == -1 || game->floor.g == -1 || game->floor.b == -1)
		return (print_error_message(ERROR_FLOOR), 0);
	if (game->ceiling.r == -1 || game->ceiling.g == -1 || game->ceiling.b == -1)
		return (print_error_message(ERROR_CEILING), 0);
	return (1);
}

int	process_header_line(char *line, t_game *game)
{
	if (is_map_line(line))
	{
		if (!check_header_complete(game))
		{
			free(line);
			return (PARSE_ERROR);
		}
		return (PARSE_HEADER_COMPLETE);
	}
	if (!parse_header_line(line, game))
	{
		printf(ERROR_MAP_HEADER);
		free_textures(game);
		free(line);
		return (PARSE_ERROR);
	}
	free(line);
	return (PARSE_SUCCESS);
}

int	parse_file_header(int fd, t_game *game, char **line)
{
	int	result;

	*line = get_next_line(fd);
	while (*line != NULL)
	{
		result = process_header_line(*line, game);
		if (result == PARSE_ERROR)
			return (PARSE_ERROR);
		if (result == PARSE_HEADER_COMPLETE)
			return (PARSE_SUCCESS);
		*line = get_next_line(fd);
	}
	print_error_message(ERROR_MAP_HEADER);
	return (PARSE_ERROR);
}
