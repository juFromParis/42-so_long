/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 10:02:12 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/27 14:00:09 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# ifndef MAX_WIDTH
#  define MAX_WIDTH 50
# endif

# ifndef MAX_HEIGHT
#  define MAX_HEIGHT 30
# endif

# ifndef RES
#  define RES 32
# endif

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <mlx.h>
# include "ft_printf.h"

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	char	**map_control;
	int		map_w;
	int		map_h;
	int		count_lines;
	void	*img_wall;
	void	*img_floor;
	void	*img_hero;
	void	*img_exit;
	void	*img_item;
	int		hero_x;
	int		hero_y;
	int		max_x;
	int		max_y;
	int		is_finished;
	int		item_left;
	int		exit_open;
	int		count_move;
	int		access_item;
	int		access_exit;
	int		count_p;
	int		count_e;
}	t_game;

int		ft_strlen(const char *str);
char	*ft_strchr(char	*str, int c);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strdup(char *src);
char	*ft_strjoin(char const *s1, char const *s2);
char	*get_next_line(int fd);
void	*ft_memset(void *b, int c, size_t len);
int		is_ber_file(const char *file);
char	**read_map(char *file);

int		count_lines(const char *file);
void	read_ber(t_game *game, char *file);
void	check_item_left(t_game *game);
int		is_map_valid(t_game *game);
int		is_border_valid(t_game *game);
void	reset_visited(t_game *game);
int		map_init(t_game *game);
void	put_image(t_game *game, char c, int x, int y);
int		get_map_width(char **map, int resolution);
int		get_map_height(char **map, int resolution);
void	update_map(t_game *game);

void	game_start(t_game *game);
void	get_max_pos(t_game *game);
void	get_hero_pos(t_game *game);

void	update_bloc(t_game *game, int nx, int ny);
int		is_player_bloc(t_game *game, int new_x, int new_y);
int		is_access_bloc(t_game *game, int new_x, int new_y);
int		is_item_bloc(t_game *game, int new_x, int new_y);

void	move_up(t_game *game);
void	move_left(t_game *game);
void	move_down(t_game *game);
void	move_right(t_game *game);

int		stop_loop(t_game *game);
void	destroy_images(t_game *game);
void	free_error(t_game *game);
void	free_map(char **map);
void	check_game_finished(t_game *game, int new_x, int new_y);
int		game_over(t_game *game);

#endif