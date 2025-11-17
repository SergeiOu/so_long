/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_flood.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sounania <sounania@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 11:45:01 by sounania          #+#    #+#             */
/*   Updated: 2025/11/15 11:52:49 by sounania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	flood(t_flood *f, int y, int x)
{
	if (y < 0 || y >= f->rows || x < 0 || x >= f->cols)
		return ;
	if (f->g[y][x] == '1' || f->g[y][x] == 'V')
		return ;
	if (f->g[y][x] == 'E')
	{
		f->exit_found = 1;
		if (!f->allow_exit)
			return ;
	}
	else if (f->g[y][x] == 'C')
		f->coins_found++;
	f->g[y][x] = 'V';
	flood(f, y - 1, x);
	flood(f, y + 1, x);
	flood(f, y, x - 1);
	flood(f, y, x + 1);
}

void	init_flood(t_flood *f, t_game *g, char **copy, int allow)
{
	f->g = copy;
	f->rows = g->map.rows;
	f->cols = g->map.columns;
	f->coins_found = 0;
	f->exit_found = 0;
	f->allow_exit = allow;
}

void	run_flood(t_game *g, int allow, int *coins, int *exit_ok)
{
	t_flood	f;
	char	**copy;

	copy = dup_map(g->map.full, g->map.rows);
	if (!copy)
		ft_error_msg("Internal error: map duplication failed.", g);
	init_flood(&f, g, copy, allow);
	flood(&f, g->map.player.y, g->map.player.x);
	*coins = f.coins_found;
	*exit_ok = f.exit_found;
	free_map_copy(copy, g->map.rows);
}
