/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_valid.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 12:00:12 by marvin            #+#    #+#             */
/*   Updated: 2026/06/02 12:47:41 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_surrounded_by_walls(char **map, int y, int x, int y_len)
{
	if (y == 0 || y == y_len - 1)
		return (0);
	if (x == 0 || map[y][x] == '\n' || map[y][x] == '\0')
		return (0);
	if (map[y + 1][x] == ' '
		|| map[y - 1][x] == ' '
		|| map[y][x + 1] == ' '
		|| map[y][x - 1] == ' '
		|| map[y][x + 1] == '\0'
	)
		return (0);
	return (1);
}

int	is_map_valid(char **map, int y_len)
{
	int	x;
	int	y;

	y = 0;
	while (y < y_len)
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '0'
				|| map[y][x] == 'S'
				|| map[y][x] == 'N'
				|| map[y][x] == 'W'
				|| map[y][x] == 'E')
			{
				if (!is_surrounded_by_walls(map, y, x, y_len))
					return (0);
			}
			else if (map[y][x] != '1' && map[y][x] != ' ')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}
