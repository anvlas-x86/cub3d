/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 13:03:27 by adanilov          #+#    #+#             */
/*   Updated: 2026/05/20 11:51:44 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	parsing(int fd, t_data *data)
{
	char	*line;
	char	*map_str;
	char	*tmp_map_str;
	int		map_parsed;

	map_str = ft_strdup("");
	map_parsed = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (is_map(line))
		{
			tmp_map_str = map_str;
			map_str = ft_strjoin(tmp_map_str, line);
			free(tmp_map_str);
			map_parsed = 1;
		}
		else
		{
			if (map_parsed)
			{
				free(line);
				continue ;
			}
			parse_textures(skip_spaces(line), &(data->textures));
		}
		free(line);
	}
	close(fd);
	parse_map(map_str, data);
	free(map_str);
	return (0);
}
