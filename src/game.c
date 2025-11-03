/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 13:24:43 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/22 14:07:26 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	key_press(int keycode, t_game *game)
{
	if (keycode == 119 || keycode == 13)
		move_up(game);
	else if (keycode == 97 || keycode == 0)
		move_left(game);
	else if (keycode == 115 || keycode == 1)
		move_down(game);
	else if (keycode == 100 || keycode == 2)
		move_right(game);
	else if (keycode == 65307 || keycode == 53)
		stop_loop(game);
	return (0);
}

void	game_start(t_game *game)
{
	game->count_move = 0;
	game->exit_open = 0;
	game->is_finished = 0;
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 17, 0, stop_loop, game);
	mlx_loop(game->mlx);
	game_over(game);
}

void	get_max_pos(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (game->map[0][x] && game->map[0][x] != '\n')
		x++;
	y = 0;
	while (game->map[y])
		y++;
	game->max_x = x - 1;
	game->max_y = y - 1;
}

void	get_hero_pos(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	game->hero_x = -1;
	game->hero_y = -1;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'P')
			{
				game->hero_x = x;
				game->hero_y = y;
			}
			x++;
		}
		y++;
	}
}

void	check_game_finished(t_game *game, int new_x, int new_y)
{
	if (game->map[new_y][new_x] == 'E' && game->exit_open == 1)
	{
		game->is_finished = 1;
		stop_loop(game);
	}
}
