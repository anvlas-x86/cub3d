/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:22:03 by adanilov          #+#    #+#             */
/*   Updated: 2026/05/20 09:20:37 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_texture_data(t_textures *textures)
{
	textures->no_texture = NULL;
	textures->so_texture = NULL;
	textures->we_texture = NULL;
	textures->ea_texture = NULL;
	textures->f_color = 0;
	textures->c_color = 0;
}

// void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
// {
// 	char	*dst;

// 	dst = img->addr + (y * img->length + x * (img->bits_per_pixel / 8));
// 	*(unsigned int*)dst = color;
// }

int	main(int ac, char **av)
{
	(void)ac;
	(void)**av;
	t_data		*data;
	// t_img		img;
	
	data = malloc(sizeof(t_data));
	data->textures = malloc(sizeof(t_textures));
	
	init_texture_data(data.textures);

	parsing("maps/1.cub", data);

	// ...Raycaster main code
	
	free_map(data);
	free(data->textures);
	free(data);
	return (0);
}
