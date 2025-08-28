/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 00:00:00 by snakajim          #+#    #+#             */
/*   Updated: 2025/08/24 17:19:16 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	init_buffer(t_game *game)
{
	int	i;

	game->buf = malloc(sizeof(int *) * WINDOW_HEIGHT);
	if (!game->buf)
	{
		free_map_grid(game);
		return (0);
	}
	i = 0;
	while (i < WINDOW_HEIGHT)
		game->buf[i++] = NULL;
	i = 0;
	while (i < WINDOW_HEIGHT)
	{
		game->buf[i] = malloc(sizeof(int) * WINDOW_WIDTH);
		if (!game->buf[i])
		{
			free_map_grid(game);
			free_buffer(game);
			return (0);
		}
		i++;
	}
	return (1);
}
