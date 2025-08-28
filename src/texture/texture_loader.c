/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 18:57:01 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	load_east_texture(t_game *game)
{
	char	*texture_path;

	texture_path = game->textures[EAST].path;
	game->textures[EAST].img = mlx_xpm_file_to_image(game->mlx.mlx,
			texture_path, &game->textures[EAST].width,
			&game->textures[EAST].height);
	if (!game->textures[EAST].img)
		return (false);
	game->textures[EAST].data = mlx_get_data_addr(game->textures[EAST].img,
			&game->textures[EAST].bpp, &game->textures[EAST].line_len,
			&game->textures[EAST].endian);
	return (true);
}

static bool	load_west_texture(t_game *game)
{
	char	*texture_path;

	texture_path = game->textures[WEST].path;
	game->textures[WEST].img = mlx_xpm_file_to_image(game->mlx.mlx,
			texture_path, &game->textures[WEST].width,
			&game->textures[WEST].height);
	if (!game->textures[WEST].img)
		return (false);
	game->textures[WEST].data = mlx_get_data_addr(game->textures[WEST].img,
			&game->textures[WEST].bpp, &game->textures[WEST].line_len,
			&game->textures[WEST].endian);
	return (true);
}

static bool	load_south_texture(t_game *game)
{
	char	*texture_path;

	texture_path = game->textures[SOUTH].path;
	game->textures[SOUTH].img = mlx_xpm_file_to_image(game->mlx.mlx,
			texture_path, &game->textures[SOUTH].width,
			&game->textures[SOUTH].height);
	if (!game->textures[SOUTH].img)
		return (false);
	game->textures[SOUTH].data = mlx_get_data_addr(game->textures[SOUTH].img,
			&game->textures[SOUTH].bpp, &game->textures[SOUTH].line_len,
			&game->textures[SOUTH].endian);
	return (true);
}

static bool	load_north_texture(t_game *game)
{
	char	*texture_path;

	texture_path = game->textures[NORTH].path;
	game->textures[NORTH].img = mlx_xpm_file_to_image(game->mlx.mlx,
			texture_path, &game->textures[NORTH].width,
			&game->textures[NORTH].height);
	if (!game->textures[NORTH].img)
		return (false);
	game->textures[NORTH].data = mlx_get_data_addr(game->textures[NORTH].img,
			&game->textures[NORTH].bpp, &game->textures[NORTH].line_len,
			&game->textures[NORTH].endian);
	return (true);
}

bool	setup_textures(t_game *game)
{
	if (!load_east_texture(game))
		return (false);
	if (!load_west_texture(game))
		return (false);
	if (!load_south_texture(game))
		return (false);
	if (!load_north_texture(game))
		return (false);
	return (true);
}
