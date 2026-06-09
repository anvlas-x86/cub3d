/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_too_small.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 12:00:12 by marvin            #+#    #+#             */
/*   Updated: 2026/06/02 11:07:08 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_map_too_small(char **map, int y_len)
{
	int	x;
	int	y;
	int	floors;

	y = 0;
	floors = 0;
	while (y < y_len)
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '0')
				floors++;
			x++;
		}
		y++;
	}
	return (floors == 0);
}
