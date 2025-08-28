/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 00:32:26 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 18:58:02 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	initialize_cub_game(t_game *game)
{
	if (!init_buffer(game))
		return (0);
	if (game->player.init_player_direction == 'N')
		set_player_direction_north(&game->player);
	else if (game->player.init_player_direction == 'E')
		set_player_direction_east(&game->player);
	else if (game->player.init_player_direction == 'W')
		set_player_direction_west(&game->player);
	else if (game->player.init_player_direction == 'S')
		set_player_direction_south(&game->player);
	return (1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_memset(&game, 0, sizeof(t_game));
	if (!validate_command_line_arguments(argc, argv))
		return (1);
	if (!parse_map_file(argv[1], &game))
		return (1);
	if (!initialize_cub_game(&game))
		return (cleanup_all(&game), 1);
	if (!init_minilibx(&game))
		return (cleanup_all(&game), 1);
	if (!setup_textures(&game))
		return (cleanup_all(&game), 1);
	render_xmp_texture_frame(&game);
	mlx_loop_hook(game.mlx.mlx, main_loop, &game);
	mlx_hook(game.mlx.win, 2, 1L << 0, interactive_key_press, &game);
	mlx_hook(game.mlx.win, 3, 1L << 1, interactive_key_release, &game);
	mlx_hook(game.mlx.win, 17, 0, close_hook, &game);
	mlx_loop(game.mlx.mlx);
	cleanup_all(&game);
	return (0);
}
