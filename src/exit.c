/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 14:34:46 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 15:12:20 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_error(t_game *game)
{
	if (!game)
		return ;
	destroy_images(game);
	if (game->mlx && game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map)
	{
		free_map(game->map);
		game->map = NULL;
	}
	free(game);
	ft_printf("Error\nCarte invalide\n");
}

void	free_map(char **map)
{
	int	y;

	if (!map)
		return ;
	y = 0;
	while (map[y])
	{
		free(map[y]);
		map[y] = NULL;
		y++;
	}
	free(map);
}

int	stop_loop(t_game *game)
{
	mlx_loop_end(game->mlx);
	return (0);
}

void	destroy_images(t_game *game)
{	
	if (!game || !game->mlx)
		return ;
	if (game->img_floor)
		mlx_destroy_image(game->mlx, game->img_floor);
	if (game->img_wall)
		mlx_destroy_image(game->mlx, game->img_wall);
	if (game->img_hero)
		mlx_destroy_image(game->mlx, game->img_hero);
	if (game->img_exit)
		mlx_destroy_image(game->mlx, game->img_exit);
	if (game->img_item)
		mlx_destroy_image(game->mlx, game->img_item);
	game->img_floor = NULL;
	game->img_wall = NULL;
	game->img_hero = NULL;
	game->img_exit = NULL;
	game->img_item = NULL;
}

int	game_over(t_game *game)
{
	destroy_images(game);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map)
	{
		free_map(game->map);
		game->map = NULL;
	}
	if (game->is_finished == 1)
		ft_printf("[[[[ CONGRATULATION !! YOU FINISHED THE GAME !! ]]]]\n");
	else
		ft_printf("[[[[ GAME OVER.. ]]]]\n");
	return (0);
}
