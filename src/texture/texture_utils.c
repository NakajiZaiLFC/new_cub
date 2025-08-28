/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 03:24:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 20:28:48 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	get_texture_index(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir_x > 0)
			return (EAST);
		else
			return (WEST);
	}
	else
	{
		if (ray->dir_y > 0)
			return (SOUTH);
		else
			return (NORTH);
	}
}

int	get_texture_color(t_game *game, t_ray *ray, int tex_x, int tex_y)
{
	int	texture_index;
	int	*texture_data;
	int	color;

	texture_index = get_texture_index(ray);
	texture_data = (int *)game->textures[texture_index].data;
	if (texture_data == NULL)
		return (0xFF0000);
	color = texture_data[tex_y * TEXTURE_SIZE + tex_x];
	return (color);
}
