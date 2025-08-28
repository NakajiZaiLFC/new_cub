/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_texture_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 11:39:25 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 15:34:01 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
	画像ファイルの存在と形式の確認を行う関数
*/
static int	check_texture_file_exists(char *filepath)
{
	char	*ext;

	if (!filepath || *filepath == '\0')
		return (free(filepath), 0);
	if (access(filepath, F_OK) != 0)
	{
		printf(ERROR_TEXTURE_NOT_FOUND);
		return (free(filepath), 0);
	}
	if (access(filepath, R_OK) != 0)
	{
		printf(ERROR_TEXTURE_NOT_READABLE);
		return (free(filepath), 0);
	}
	ext = ft_strrchr(filepath, '.');
	if (!ext || ft_strncmp(ext, ".xpm", 4) != 0)
	{
		printf(ERROR_TEXTURE_INVALID_FORMAT);
		return (free(filepath), 0);
	}
	return (1);
}

/*
	データ検証と格納を行う関数
*/
int	parse_texture_line(char *line, t_texture *dst)
{
	char	*path;

	if (dst->path != NULL)
	{
		printf(ERROR_TEXTURE_DUPLICATE);
		return (0);
	}
	while (is_space_char(*line))
		line++;
	if (*line == '\0' || *line == '\n')
	{
		printf(ERROR_TEXTURE_PATH_EMPTY);
		return (0);
	}
	path = ft_strtrim(line, "\n \t\r");
	if (!path)
		return (0);
	if (!check_texture_file_exists(path))
	{
		return (0);
	}
	dst->path = path;
	return (1);
}
