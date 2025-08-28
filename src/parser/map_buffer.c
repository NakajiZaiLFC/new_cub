/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_buffer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 15:17:28 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 16:39:03 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_line_width_until_nl(char *s)
{
	int	len;

	if (s == NULL)
		return (0);
	len = 0;
	while (s[len] && s[len] != '\n')
		len++;
	return (len);
}

int	append_line_to_buffer(char **dst_buf, char *line)
{
	char	*new_buf;

	if (line == NULL)
		return (1);
	if (*dst_buf == NULL)
	{
		new_buf = ft_strdup(line);
	}
	else
	{
		new_buf = ft_strjoin(*dst_buf, line);
	}
	if (new_buf == NULL)
		return (0);
	free(*dst_buf);
	*dst_buf = new_buf;
	return (1);
}

int	append_line(char **buf, char **line, int *max_width, int *max_height)
{
	int	line_width;

	if (line == NULL || *line == NULL)
		return (1);
	line_width = get_line_width_until_nl(*line);
	if (!append_line_to_buffer(buf, *line))
	{
		free(*line);
		*line = NULL;
		return (0);
	}
	if (line_width > *max_width)
		*max_width = line_width;
	(*max_height)++;
	free(*line);
	*line = NULL;
	return (1);
}
