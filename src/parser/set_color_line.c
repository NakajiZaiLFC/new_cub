/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_color_line.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 03:24:55 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 15:34:31 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_color_value(const char *str, int *value)
{
	int	num;
	int	digit;

	num = 0;
	digit = 0;
	while (is_space_char(*str))
		str++;
	while (ft_isdigit(*str))
	{
		num = num * 10 + (*str - '0');
		str++;
		digit = 1;
	}
	if (!digit || num < 0 || num > 255)
	{
		printf(ERROR_COLOR_INVALID);
		return (0);
	}
	*value = num;
	return (1);
}

static int	parse_color_component(char **line, int *value)
{
	if (!is_valid_color_value(*line, value))
		return (0);
	while (ft_isdigit(**line))
		(*line)++;
	if (**line != ',')
		return (0);
	(*line)++;
	return (1);
}

static int	parse_rgb_values(char *line, int *r, int *g, int *b)
{
	while (is_space_char(*line))
		line++;
	if (!parse_color_component(&line, r))
		return (0);
	if (!parse_color_component(&line, g))
		return (0);
	if (!is_valid_color_value(line, b))
		return (0);
	while (ft_isdigit(*line))
		line++;
	while (is_space_char(*line))
		line++;
	if (*line != '\0' && *line != '\n')
		return (0);
	return (1);
}

int	parse_color_line(char *line, t_color *dst)
{
	int	r;
	int	g;
	int	b;

	if (dst->r != -1)
	{
		printf(ERROR_COLOR_DUPLICATE);
		return (0);
	}
	if (!parse_rgb_values(line, &r, &g, &b))
		return (0);
	dst->r = r;
	dst->g = g;
	dst->b = b;
	dst->hex = (r << 16) | (g << 8) | b;
	return (1);
}
