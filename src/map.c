/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:27:09 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 13:52:54 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	get_map_height(char **map, int resolution)
{
	int	y;

	y = 0;
	while (map[y])
		y++;
	return (y * resolution);
}

int	get_map_width(char **map, int resolution)
{
	int	x;

	x = 0;
	while (map[0][x])
		x++;
	x--;
	return (x * resolution);
}

void	update_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == '0')
				mlx_put_image_to_window(game->mlx,
					game->win, game->img_floor, x * RES, y * RES);
			else if (game->map[y][x] == 'P')
				mlx_put_image_to_window(game->mlx,
					game->win, game->img_hero, x * RES, y * RES);
			x++;
		}
		y++;
	}
}
