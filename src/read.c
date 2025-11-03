/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 13:52:09 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 15:32:35 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	count_lines(const char *file)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	line = get_next_line(fd);
	count = 0;
	while (line != NULL)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

int	is_ber_file(const char *file)
{
	size_t	len;

	if (!file)
		return (0);
	len = ft_strlen(file);
	if (len < 4)
		return (0);
	if (ft_strcmp(file + len - 4, ".ber") == 0)
		return (1);
	return (0);
}

void	read_ber(t_game *game, char *file)
{
	int		fd;
	int		y;
	char	*line;

	if (!game || !is_ber_file(file))
		return ;
	game->count_lines = count_lines(file);
	if (game->count_lines <= 0)
		return ;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return ;
	game->map = malloc(sizeof(char *) * (game->count_lines + 1));
	if (!game->map)
		return ;
	y = 0;
	line = get_next_line(fd);
	while (line)
	{
		game->map[y++] = ft_strdup(line);
		free(line);
		line = get_next_line(fd);
	}
	game->map[y] = NULL;
	close(fd);
}
