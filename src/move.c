/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:54:22 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 10:33:54 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_up(t_game *game)
{
	int	nx;
	int	ny;

	nx = game->hero_x;
	ny = game->hero_y - 1;
	update_bloc(game, nx, ny);
}

void	move_left(t_game *game)
{
	int	nx;
	int	ny;

	nx = game->hero_x - 1;
	ny = game->hero_y;
	update_bloc(game, nx, ny);
}

void	move_down(t_game *game)
{
	int	nx;
	int	ny;

	nx = game->hero_x;
	ny = game->hero_y + 1;
	update_bloc(game, nx, ny);
}

void	move_right(t_game *game)
{
	int	nx;
	int	ny;

	nx = game->hero_x + 1;
	ny = game->hero_y;
	update_bloc(game, nx, ny);
}

void	check_item_left(t_game *game)
{
	int	x;
	int	y;

	game->item_left = 0;
	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'C')
				game->item_left++;
			x++;
		}
		y++;
	}
}
