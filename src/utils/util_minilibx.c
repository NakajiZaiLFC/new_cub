/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_minilibx.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 20:29:18 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	init_minilibx(t_game *game)
{
	game->mlx.mlx = mlx_init();
	if (!game->mlx.mlx)
		return (false);
	game->mlx.win = mlx_new_window(game->mlx.mlx, WINDOW_WIDTH, WINDOW_HEIGHT,
			"cub3D");
	if (!game->mlx.win)
		return (false);
	game->mlx.img.img = mlx_new_image(game->mlx.mlx, WINDOW_WIDTH,
			WINDOW_HEIGHT);
	if (!game->mlx.img.img)
		return (false);
	game->mlx.img.data = (int *)mlx_get_data_addr(game->mlx.img.img,
			&(game->mlx.img.bpp), &(game->mlx.img.size_l),
			&(game->mlx.img.endian));
	if (!game->mlx.img.data)
		return (false);
	return (true);
}
