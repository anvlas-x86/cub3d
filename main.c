/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artemdanilov <artemdanilov@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:22:03 by adanilov          #+#    #+#             */
/*   Updated: 2026/05/20 12:00:18 by artemdanilo      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_texture_data(t_textures *textures)
{
	textures->no_texture = NULL;
	textures->so_texture = NULL;
	textures->we_texture = NULL;
	textures->ea_texture = NULL;
	textures->f_color = -1;
	textures->c_color = -1;
	textures->duplicates = 0;
}

// void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
// {
// 	char	*dst;

// 	dst = img->addr + (y * img->length + x * (img->bits_per_pixel / 8));
// 	*(unsigned int*)dst = color;
// }

int	main(int ac, char **av)
{
	t_data		*data;
	char		*path;
	int			fd;
	// t_img		img;

	if (ac < 2 || !av[1] || !av[1][0])
	{
		print_error("Parameter is missing");
		return (1);
	}
	path = av[1];

	if (ft_strncmp(get_file_extension(path), "cub", 3) != 0)
	{
		print_error("The file extension is not valid");
		return (1);
	}
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		print_error("File is empty");
		return (1);
	}

	data = malloc(sizeof(t_data));
	data->textures = malloc(sizeof(t_textures));
	
	init_texture_data(data->textures);
	parsing(fd, data);

	if (!data_validation(data))
	{
		free_map(data);
		free_textures(data->textures);
		free(data);
		return (1);
	}

	// ...Raycaster main code
	
	free_map(data);
	free_textures(data->textures);
	free(data);
	return (0);
}
