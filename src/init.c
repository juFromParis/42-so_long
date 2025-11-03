/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 14:12:47 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/22 17:34:41 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_images(t_game *game, int *width, int *height)
{
	game->img_floor = mlx_xpm_file_to_image(game->mlx,
			"sprites/floor-32.xpm", width, height);
	game->img_wall = mlx_xpm_file_to_image(game->mlx,
			"sprites/wall-32.xpm", width, height);
	game->img_hero = mlx_xpm_file_to_image(game->mlx,
			"sprites/hero-d-32.xpm", width, height);
	game->img_exit = mlx_xpm_file_to_image(game->mlx,
			"sprites/exit-32.xpm", width, height);
	game->img_item = mlx_xpm_file_to_image(game->mlx,
			"sprites/item-32.xpm", width, height);
}

int	is_images_loaded(t_game *game)
{
	if (!game->img_floor || !game->img_wall || !game->img_hero
		|| !game->img_exit || !game->img_item)
		return (0);
	return (1);
}

void	put_image(t_game *game, char c, int x, int y)
{
	if (c == '1')
		mlx_put_image_to_window(game->mlx,
			game->win, game->img_wall, x * RES, y * RES);
	else if (c == '0')
		mlx_put_image_to_window(game->mlx,
			game->win, game->img_floor, x * RES, y * RES);
	else if (c == 'P')
		mlx_put_image_to_window(game->mlx,
			game->win, game->img_hero, x * RES, y * RES);
	else if (c == 'E')
		mlx_put_image_to_window(game->mlx,
			game->win, game->img_exit, x * RES, y * RES);
	else if (c == 'C')
		mlx_put_image_to_window(game->mlx,
			game->win, game->img_item, x * RES, y * RES);
}

void	draw_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == '1')
				put_image(game, '1', x, y);
			else if (game->map[y][x] == '0')
				put_image(game, '0', x, y);
			else if (game->map[y][x] == 'P')
				put_image(game, 'P', x, y);
			else if (game->map[y][x] == 'E')
				put_image(game, 'E', x, y);
			else if (game->map[y][x] == 'C')
				put_image(game, 'C', x, y);
			x++;
		}
		y++;
	}
}

int	map_init(t_game *game)
{
	int	width;
	int	height;

	game->map_w = get_map_width(game->map, RES);
	game->map_h = get_map_height(game->map, RES);
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx, game->map_w, game->map_h, "So Long");
	if (!game->win)
		return (0);
	load_images(game, &width, &height);
	if (!is_images_loaded(game))
		return (0);
	draw_map(game);
	return (1);
}
