/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_mem.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artemdanilov <artemdanilov@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 11:47:53 by adanilov          #+#    #+#             */
/*   Updated: 2026/05/20 12:02:40 by artemdanilo      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	free_map(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->rows)
		free(data->map[i++]);
	free(data->map);
}

void	free_textures(t_textures *textures)
{
	free(textures->no_texture);
	free(textures->so_texture);
	free(textures->we_texture);
	free(textures->ea_texture);
	free(textures);
}
