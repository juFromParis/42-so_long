/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 12:57:54 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 15:33:39 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	test_move_from(t_game *game, int new_x, int new_y)
{
	if (!game || !game->map_control || new_y < 0
		|| new_y >= game->count_lines || new_x < 0 || new_x > game->max_x)
		return ;
	if (!game->map_control[new_y] || !game->map_control[new_y][new_x])
		return ;
	if (game->map_control[new_y][new_x] == 'E')
		game->access_exit++;
	if (game->map_control[new_y][new_x] == 'C')
	{
		game->access_item++;
		game->map_control[new_y][new_x] = '0';
		reset_visited(game);
		test_move_from(game, game->hero_x, game->hero_y);
	}
	if (game->access_item == game->item_left)
		game->exit_open = 1;
	game->map_control[new_y][new_x] = 'V';
	if (is_access_bloc(game, new_x - 1, new_y))
		test_move_from(game, new_x - 1, new_y);
	if (is_access_bloc(game, new_x + 1, new_y))
		test_move_from(game, new_x + 1, new_y);
	if (is_access_bloc(game, new_x, new_y - 1))
		test_move_from(game, new_x, new_y - 1);
	if (is_access_bloc(game, new_x, new_y + 1))
		test_move_from(game, new_x, new_y + 1);
}

void	gen_map_for_test(t_game *game)
{
	int	i;
	int	j;

	if (!game || !game->map || !game->count_lines)
		return ;
	game->map_control = malloc(sizeof(char *) * (game->count_lines + 1));
	if (!game->map_control)
		return ;
	i = 0;
	while (i < game->count_lines)
	{
		game->map_control[i] = ft_strdup(game->map[i]);
		if (!game->map_control[i])
		{
			j = 0;
			while (j < i)
				free(game->map_control[j++]);
			free(game->map_control);
			game->map_control = NULL;
			return ;
		}
		i++;
	}
	game->map_control[game->count_lines] = NULL;
}

int	is_rectangular(t_game *game)
{
	int	y;
	int	x;
	int	expected_w;
	int	len;

	if (!game || !game->map || !game->map[0])
		return (0);
	expected_w = game->max_x + 1;
	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x] && game->map[y][x] != '\n')
			x++;
		len = x;
		if (len != expected_w)
			return (0);
		if (game->map[y][x] == '\n' && game->map[y][x + 1] != '\0')
			return (0);
		y++;
	}
	if (y != game->max_y + 1)
		return (0);
	return (1);
}

int	check_char_errors(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] != '0' && game->map[y][x] != '1'
				&& game->map[y][x] != 'C' && game->map[y][x] != 'E'
				&& game->map[y][x] != 'P' && game->map[y][x] != '\n')
				return (1);
			if (game->map[y][x] == 'P')
				game->count_p++;
			if (game->map[y][x] == 'E')
				game->count_e++;
			x++;
		}
		y++;
	}
	if (game->count_p > 1 || game->count_e > 1)
		return (1);
	return (0);
}

int	is_map_valid(t_game *game)
{
	game->count_p = 0;
	game->count_e = 0;
	game->access_exit = 0;
	game->access_item = 0;
	if (!game || game->hero_x < 0 || game->hero_y < 0)
		return (0);
	gen_map_for_test(game);
	if (!game->map_control)
		return (0);
	test_move_from(game, game->hero_x, game->hero_y);
	if (game->access_exit < 1 || game->access_item < 1
		|| game->access_item != game->item_left
		|| !is_rectangular(game) || check_char_errors(game)
		|| !is_border_valid(game))
	{
		free_map(game->map_control);
		game->map_control = NULL;
		return (0);
	}
	free_map(game->map_control);
	game->map_control = NULL;
	game->exit_open = 0;
	return (1);
}
