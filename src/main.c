/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 10:11:21 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 13:46:47 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	*game;

	if (argc != 2)
		return (1);
	game = malloc(sizeof(*game));
	if (!game)
		return (free_error(game), 1);
	ft_memset(game, 0, sizeof(*game));
	read_ber(game, argv[1]);
	if (!game->map || game->map[0] == NULL)
		return (free_error(game), 1);
	check_item_left(game);
	get_max_pos(game);
	if (game->max_x + 1 > MAX_WIDTH || game->max_y + 1 > MAX_HEIGHT)
		return (free_error(game), 1);
	get_hero_pos(game);
	if (game->hero_x == -1 || game->hero_y == -1)
		return (free_error(game), 1);
	if (!is_map_valid(game))
		return (free_error(game), 1);
	if (!map_init(game))
		return (free_error(game), 1);
	game_start(game);
	free(game);
	return (0);
}
