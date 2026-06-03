/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 13:03:27 by adanilov          #+#    #+#             */
/*   Updated: 2026/06/03 12:12:41 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	parsing(int fd, t_data *data)
{
	char	*line;
	char	*map_str;
	char	*tmp_map_str;
	int		map_parsed;
	int		map_end;

	map_str = ft_strdup("");
	map_parsed = 0;
	map_end = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (is_map(line))
		{
			trim_trailing_spaces(line);
			if (map_end)
			{
				free(map_str);
				map_str = NULL;
				break ;
			}
			tmp_map_str = map_str;
			map_str = ft_strjoin(tmp_map_str, line);
			free(tmp_map_str);
			map_parsed = 1;
		}
		else
		{
			if (map_parsed)
			{
				map_end = 1;
				free(line);
				continue ;
			}
			parse_textures(skip_spaces(line), &(data->textures));
		}
		free(line);
	}
	close(fd);
	if (!map_str)
		return (1);
	parse_map(map_str, data);
	free(map_str);
	return (0);
}
