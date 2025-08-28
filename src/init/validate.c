/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: snakajim <snakajim@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 00:35:33 by msawada           #+#    #+#             */
/*   Updated: 2025/08/24 00:24:36 by snakajim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	verify_file_extension_is_cub(char *filename)
{
	size_t	name_len;
	size_t	ext_len;

	name_len = ft_strlen(filename);
	ext_len = ft_strlen(".cub");
	if (name_len < ext_len)
		return (0);
	if (ft_strncmp(filename + name_len - ext_len, ".cub", ext_len) != 0)
		return (0);
	return (1);
}

int	verify_file_exists_and_readable(char *filepath)
{
	int	fd;

	fd = open(filepath, O_RDONLY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

int	validate_command_line_arguments(int argc, char **argv)
{
	if (argc != 2)
	{
		print_error_message(ERROR_ARGC);
		print_error_message(ERROR_USAGE);
		return (0);
	}
	if (!verify_file_extension_is_cub(argv[1]))
	{
		print_error_message(ERROR_EXTENSION);
		return (0);
	}
	if (!verify_file_exists_and_readable(argv[1]))
	{
		print_error_message(ERROR_FILE_READ);
		return (0);
	}
	return (1);
}
