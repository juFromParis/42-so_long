/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 12:00:04 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 12:00:26 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	reset_visited(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map_control[y])
	{
		x = 0;
		while (game->map_control[y][x])
		{
			if (game->map_control[y][x] == 'V')
				game->map_control[y][x] = '0';
			x++;
		}
		y++;
	}
}
