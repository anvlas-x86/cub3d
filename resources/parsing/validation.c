/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artemdanilov <artemdanilov@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 08:26:50 by adanilov          #+#    #+#             */
/*   Updated: 2026/06/02 14:39:19 by artemdanilo      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	array_of_textures(void **arr, t_textures *t)
{
	arr[0] = t->no_texture;
	arr[1] = t->so_texture;
	arr[2] = t->we_texture;
	arr[3] = t->ea_texture;
}

int	textures_validation(t_textures *t)
{
	void	*arr_t[4];
	int		i;
	int		fd;

	i = 0;
	array_of_textures(arr_t, t);
	while (i < 4)
	{
		if (!is_texture_path_valid(arr_t[i]))
			return (0);
		fd = open(arr_t[i], O_RDONLY);
		if (fd == -1)
			return (0);
		i++;
	}
	return (1);
}

int	data_validation(t_data *data)
{
	int	is_valid;

	is_valid = 1;
	if (data->rows == 0)
		is_valid = print_error("Map is missing or incorrect");
	else
	{
		// NOT MANDATORY
		// Convert these checks into single function.
		if (!is_map_valid(data->map, data->rows))
			is_valid = print_error("Map is invalid");
		if (!is_single_player(data->map, data->rows))
			is_valid = print_error("There should be exactly ONE player");
		if (is_map_too_small(data->map, data->rows))
			is_valid = print_error("Map is too small");
	}
	if (!textures_validation((&data->textures)))
		is_valid = print_error("Texture path is missing or incorrect");
	if ((&data->textures)->f_color < 0 || (&data->textures)->c_color < 0)
		is_valid = print_error("Color is missing or incorrect");
	if ((&data->textures)->duplicates)
		is_valid = print_error("Duplicates found");
	return (is_valid);
}
