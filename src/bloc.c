/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bloc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 12:27:19 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 15:05:33 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_bloc(t_game *game, int nx, int ny)
{
	if (is_player_bloc(game, nx, ny))
	{
		if (is_item_bloc(game, nx, ny))
		{
			game->item_left--;
			if (game->item_left <= 0)
				game->exit_open = 1;
		}
		check_game_finished(game, nx, ny);
		if (nx != game->hero_x)
		{
			game->map[game->hero_y][game->hero_x] = '0';
			game->hero_x = nx;
			game->map[game->hero_y][game->hero_x] = 'P';
		}
		else if (ny != game->hero_y)
		{
			game->map[game->hero_y][game->hero_x] = '0';
			game->hero_y = ny;
			game->map[game->hero_y][game->hero_x] = 'P';
		}
		game->count_move++;
		ft_printf("Move : %d\n", game->count_move);
		update_map(game);
	}
}

int	is_access_bloc(t_game *game, int new_x, int new_y)
{
	if (!game || !game->map_control || new_y < 0
		|| new_y >= game->count_lines || new_x < 0 || new_x > game->max_x)
		return (0);
	if (new_x < 0 || new_y < 0)
		return (0);
	else if (new_x > game->max_x || new_y > game->max_y)
		return (0);
	else if (game->map_control[new_y][new_x] == '1')
		return (0);
	else if (game->map_control[new_y][new_x] == 'V')
		return (0);
	else if (game->map_control[new_y][new_x] == 'E'
		&& game->access_item != game->item_left)
		return (0);
	return (1);
}

int	is_player_bloc(t_game *game, int new_x, int new_y)
{
	if (new_x < 0 || new_y < 0)
		return (0);
	else if (new_x > game->max_x || new_y > game->max_y)
		return (0);
	else if (game->map[new_y][new_x] == '1')
		return (0);
	else if (game->map[new_y][new_x] == 'V')
		return (0);
	else if (game->map[new_y][new_x] == 'E' && game->exit_open != 1)
		return (0);
	return (1);
}

int	is_item_bloc(t_game *game, int new_x, int new_y)
{
	if (game->map[new_y][new_x] == 'C')
		return (1);
	return (0);
}

int	is_border_valid(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (x == 0 || y == 0 || x == game->max_x || y == game->max_y)
			{
				if (game->map[y][x] != '1' && game->map[y][x] != '\n')
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}
