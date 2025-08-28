/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 02:55:21 by msawada           #+#    #+#             */
/*   Updated: 2025/08/28 19:12:04 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_space_char(char c)
{
	return (c == ' ' || c == '\t' || c == '\v' || c == '\f' || c == '\r'
		|| c == '\n');
}

int	is_empty_line(char *line)
{
	while (*line)
	{
		if (!is_space_char(*line))
			return (0);
		line++;
	}
	return (1);
}

int	is_map_line(char *line)
{
	while (is_space_char(*line))
		line++;
	if (*line == '\0')
		return (0);
	while (*line)
	{
		if (!(*line == '0' || *line == '1' || *line == 'N' || *line == 'S'
				|| *line == 'E' || *line == 'W' || is_space_char(*line)))
			return (0);
		line++;
	}
	return (1);
}

int	validate_map_size(int width, int height)
{
	if (width > MAX_MAP_WIDTH || height > MAX_MAP_HEIGHT)
	{
		print_error_message(ERROR_MAP_TOO_LARGE);
		return (0);
	}
	return (1);
}
