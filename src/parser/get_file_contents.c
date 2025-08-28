/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_file_contents.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 03:05:23 by msawada           #+#    #+#             */
/*   Updated: 2025/08/26 16:06:45 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_map(t_game *game)
{
	game->map.grid = NULL;
	game->map.width = 0;
	game->map.height = 0;
}

int	parse_map_file(char *map_file_path, t_game *game)
{
	int		fd;
	char	*line;

	fd = open(map_file_path, O_RDONLY);
	line = NULL;
	if (fd == -1)
	{
		print_error_message(ERROR_FILE_READ);
		return (0);
	}
	init_colors(game);
	init_textures(game);
	if (!parse_file_header(fd, game, &line))
		return (free_textures(game), close(fd), 0);
	init_map(game);
	if (!parse_map_grid_data(fd, game, &line))
		return (free_textures(game), free_map_grid(game), close(fd), 0);
	free(line);
	close(fd);
	return (1);
}
