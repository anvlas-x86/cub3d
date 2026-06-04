/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_player.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <vlasov.andrii@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 20:30:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/04 21:21:55 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  init_player                                                               */
/*                                                                            */
/*  Initializes the player's starting position and angle based on the         */
/*  character found in the map ('N', 'S', 'E', or 'W'). It searches the map   */
/*  for the player's starting point and sets the corresponding angle.         */
/* ************************************************************************** */
void	init_player(t_data *d)
{
	int	y;
	int	x;

	y = -1;
	while (++y < d->map_h)
	{
		x = -1;
		while (++x < d->map_w)
		{
			if (ft_strchr("NSEW", d->map[y][x]))
			{
				d->px = x * 64 + 32;
				d->py = y * 64 + 32;
				if (d->map[y][x] == 'N')
					d->pa = 90;
				else if (d->map[y][x] == 'S')
					d->pa = 270;
				else if (d->map[y][x] == 'E')
					d->pa = 0;
				else if (d->map[y][x] == 'W')
					d->pa = 180;
				return ;
			}
		}
	}
}

/* ************************************************************************** */
/*  handle_close                                                              */
/*                                                                            */
/*  Cleans up all allocated resources and exits the program. This function is */
/*  registered as the close event handler for the window.                     */
/* ************************************************************************** */
int	handle_close(void *param)
{
	t_data	*d;

	d = (t_data *)param;
	mlx_destroy_image(d->mlx, d->img);
	mlx_destroy_window(d->mlx, d->win);
	exit(0);
	return (0);
}
