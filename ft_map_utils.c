/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_map_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sounania <sounania@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 12:56:19 by sounania          #+#    #+#             */
/*   Updated: 2025/11/15 11:35:38 by sounania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	ft_trim_line_end(char *s)
{
	size_t	len;

	if (!s)
		return ;
	len = ft_strlen(s);
	while (len > 0 && (s[len - 1] == '\r' || s[len - 1] == ' '
			|| s[len - 1] == '\t'))
	{
		s[len - 1] = '\0';
		len--;
	}
}

void	ft_normalize_rows(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.rows)
	{
		j = 0;
		while (game->map.full[i][j])
		{
			if (game->map.full[i][j] == ' ' || game->map.full[i][j] == '\t')
				ft_error_msg("Invalid map: contains spaces or tabs.", game);
			j++;
		}
		ft_trim_line_end(game->map.full[i]);
		i++;
	}
}
