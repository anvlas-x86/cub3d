/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 13:10:36 by adanilov          #+#    #+#             */
/*   Updated: 2026/06/03 13:07:25 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	fill_map_array(char **map, char *map_str, int rows, int row_len)
{
	int	i;
	int	j;

	i = 0;
	while (i < rows)
	{
		map[i] = malloc((row_len + 1) * sizeof(char));
		j = 0;
		while (map_str[j] != '\n' && map_str[j] != '\0')
		{
			map[i][j] = map_str[j];
			j++;
		}
		map_str += j + 1;
		while (j < row_len)
		{
			map[i][j] = ' ';
			j++;
		}
		map[i][j] = '\0';
		i++;
	}
}

void	count_map(t_data *data)
{
	int	cur_len;
	int	i;

	data->row_len = 0;
	data->rows = 0;
	cur_len = 0;
	i = 0;
	while (data->map_str[i])
	{
		if (data->map_str[i] == '\n')
		{
			if (cur_len > data->row_len)
				data->row_len = cur_len;
			cur_len = 0;
			data->rows++;
		}
		else
			cur_len++;
		i++;
	}
	if (cur_len > 0)
		data->rows++;
}

void	parse_map(t_data *data)
{
	count_map(data);
	data->map = malloc(data->rows * sizeof(char *));
	if (!data->map)
		return ;
	fill_map_array(data->map, data->map_str, data->rows, data->row_len);
}
