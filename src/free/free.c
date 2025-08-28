/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/23 18:54:35 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_map_grid(t_game *game)
{
	int	i;

	if (!game->map.grid)
		return ;
	i = 0;
	while (i < game->map.height)
	{
		if (game->map.grid[i])
			free(game->map.grid[i]);
		i++;
	}
	free(game->map.grid);
	game->map.grid = NULL;
}

void	free_buffer(t_game *game)
{
	int	i;

	if (!game->buf)
		return ;
	i = 0;
	while (i < WINDOW_HEIGHT)
	{
		if (game->buf[i])
			free(game->buf[i]);
		i++;
	}
	free(game->buf);
	game->buf = NULL;
}

void	free_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].img)
		{
			mlx_destroy_image(game->mlx.mlx, game->textures[i].img);
			game->textures[i].img = NULL;
		}
		if (game->textures[i].path)
		{
			free(game->textures[i].path);
			game->textures[i].path = NULL;
		}
		i++;
	}
}

void	mlx_free(t_game *game)
{
	free_textures(game);
	if (game->mlx.img.img)
		mlx_destroy_image(game->mlx.mlx, game->mlx.img.img);
	if (game->mlx.win)
		mlx_destroy_window(game->mlx.mlx, game->mlx.win);
	if (game->mlx.mlx)
		mlx_destroy_display(game->mlx.mlx);
	free(game->mlx.mlx);
}

void	cleanup_all(t_game *game)
{
	free_buffer(game);
	free_map_grid(game);
	mlx_free(game);
}
