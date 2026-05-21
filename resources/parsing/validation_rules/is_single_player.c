/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_single_player.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 12:00:12 by marvin            #+#    #+#             */
/*   Updated: 2026/06/02 10:22:04 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_single_player(char **map, int y_len)
{
	int	x;
	int	y;
	int	player;

	y = 0;
	player = 0;
	while (y < y_len)
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'S'
				|| map[y][x] == 'N'
				|| map[y][x] == 'W'
				|| map[y][x] == 'E')
				player++;
			x++;
		}
		y++;
	}
	return (player == 1);
}
