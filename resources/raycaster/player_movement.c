/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 10:20:45 by anvlasov          #+#    #+#             */
/*   Updated: 2026/05/22 11:22:21 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	is_wall(t_data *d, float x, float y)
{
	int	mx;
	int	my;

	mx = (int)x >> 6;
	my = (int)y >> 6;
	if (mx < 0 || my < 0 || my >= d->map_h || !d->map[my])
		return (1);
	if (mx >= (int)ft_strlen(d->map[my]))
		return (1);
	return (d->map[my][mx] == '1' || d->map[my][mx] == ' ');
}

static int	is_safe(t_data *d, float x, float y)
{
	int	os;

	os = 20;
	if (!is_wall(d, x - os, y - os)
		&& !is_wall(d, x + os, y - os)
		&& !is_wall(d, x - os, y + os)
		&& !is_wall(d, x + os, y + os))
		return (1);
	return (0);
}

static void	apply_rotation(t_data *d)
{
	if (d->left)
		d->pa = fix_ang((int)(d->pa + 1.5));
	if (d->right)
		d->pa = fix_ang((int)(d->pa - 1.5));
	d->pdx = cos(deg_to_rad((int)d->pa));
	d->pdy = -sin(deg_to_rad((int)d->pa));
}

static void	calc_movement(t_data *d, float *nx, float *ny)
{
	if (d->w || d->up)
	{
		*nx += d->pdx * 1.5;
		*ny += d->pdy * 1.5;
	}
	if (d->s || d->down)
	{
		*nx -= d->pdx * 1.5;
		*ny -= d->pdy * 1.5;
	}
	if (d->a)
	{
		*nx += d->pdy * 1.5;
		*ny -= d->pdx * 1.5;
	}
	if (d->d)
	{
		*nx -= d->pdy * 1.5;
		*ny += d->pdx * 1.5;
	}
}

void	update_player(t_data *d)
{
	float	nx;
	float	ny;

	nx = 0;
	ny = 0;
	apply_rotation(d);
	calc_movement(d, &nx, &ny);
	if (is_safe(d, d->px + nx, d->py))
		d->px += nx;
	if (is_safe(d, d->px, d->py + ny))
		d->py += ny;
}
