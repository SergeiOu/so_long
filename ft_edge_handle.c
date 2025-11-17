/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_edge_handle.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sounania <sounania@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 12:48:09 by sounania          #+#    #+#             */
/*   Updated: 2025/11/15 11:53:39 by sounania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	**dup_map(char **src, int rows)
{
	char	**copy;
	int		i;

	copy = (char **)malloc(sizeof(char *) * (rows + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < rows)
	{
		copy[i] = ft_strdup(src[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[rows] = NULL;
	return (copy);
}

void	free_map_copy(char **m, int rows)
{
	int	i;

	i = 0;
	while (i < rows)
		free(m[i++]);
	free(m);
}

void	ft_check_path(t_game *g)
{
	int	coins;
	int	exit_ok;

	run_flood(g, 0, &coins, &exit_ok);
	if (coins != g->map.coins)
		ft_error_msg("Invalid map: some coins are unreachable.", g);
	run_flood(g, 1, &coins, &exit_ok);
	if (!exit_ok)
		ft_error_msg("Invalid map: exit is unreachable.", g);
}

void	ft_check_rectangular(t_game *game)
{
	size_t	w;
	int		r;

	if (game->map.rows <= 0 || !game->map.full || !game->map.full[0])
		ft_error_msg("Invalid map: empty content.", game);
	w = ft_strlen(game->map.full[0]);
	r = 1;
	while (r < game->map.rows)
	{
		if (ft_strlen(game->map.full[r]) != w)
			ft_error_msg("Invalid map: not rectangular", game);
		r++;
	}
	game->map.columns = (int)w;
}
