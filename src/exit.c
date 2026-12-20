/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpico-bu <mpico-bu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:06:45 by mpico-bu          #+#    #+#             */
/*   Updated: 2025/08/30 09:08:26 by mpico-bu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	ft_free_game(t_game *game)
{
	if (game->route_map)
		free(game->route_map);
	if (game->tex_ea)
		free(game->tex_ea);
	if (game->tex_no)
		free(game->tex_no);
	if (game->tex_so)
		free(game->tex_so);
	if (game->tex_we)
		free(game->tex_we);
	if (game->map)
		ft_matrix_free(&game->map);
}

static void	free_structs(t_game *game)
{
	if (game->player)
		free(game->player);
	if (game->cast)
		free(game->cast);
	if (game->img)
		free(game->img);
}

int	handle_exit(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (game)
	{
		if (game->mlx)
		{
			if (game->win)
				mlx_destroy_window(game->mlx, game->win);
			cleanup_mlx(game);
			mlx_destroy_display(game->mlx);
			free(game->mlx);
		}
		free_structs(game);
		ft_free_game(game);
	}
	exit(0);
}
