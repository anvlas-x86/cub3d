/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 13:03:27 by adanilov          #+#    #+#             */
/*   Updated: 2026/06/12 15:38:05 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	process_the_line(char *line, t_data *data, int *map_stat)
{
	char	*tmp_map_str;

	if (is_map(line))
	{
		trim_trailing_spaces(line);
		if (map_stat[END])
		{
			free(data->map_str);
			data->map_str = NULL;
			return (0);
		}
		tmp_map_str = data->map_str;
		data->map_str = ft_strjoin(tmp_map_str, line);
		free(tmp_map_str);
		map_stat[PARSED] = 1;
	}
	else if (map_stat[PARSED])
		map_stat[END] = 1;
	else
		parse_textures(skip_spaces(line), &(data->textures));
	return (1);
}

void	process_the_file(int fd, t_data *data)
{
	char	*line;
	int		map_stat[2];

	map_stat[PARSED] = 0;
	map_stat[END] = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			{
				free(line);
				break;
			}
		if (!process_the_line(line, data, map_stat))
		{
			free(line);
			break ;
		}
		free(line);
	}
	free_gnl_left();
	close(fd);
}

int	parsing(int fd, t_data *data)
{
	data->map_str = ft_strdup("");
	process_the_file(fd, data);
	if (!data->map_str)
		return (1);
	parse_map(data);
	free(data->map_str);
	return (0);
}
