/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 10:20:45 by anvlasov          #+#    #+#             */
/*   Updated: 2026/05/22 10:20:45 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	handle_keydown(int key, void *param)
{
	t_data	*d;

	d = (t_data *)param;
	if (key == KEY_ESC)
	{
		mlx_destroy_image(d->mlx, d->img);
		mlx_destroy_window(d->mlx, d->win);
		exit(0);
	}
	if (key == KEY_W)
		d->w = 1;
	if (key == KEY_A)
		d->a = 1;
	if (key == KEY_S)
		d->s = 1;
	if (key == KEY_D)
		d->d = 1;
	if (key == KEY_LEFT)
		d->left = 1;
	if (key == KEY_RIGHT)
		d->right = 1;
	if (key == KEY_UP)
		d->up = 1;
	if (key == KEY_DOWN)
		d->down = 1;
	return (0);
}

int	handle_keyup(int key, void *param)
{
	t_data	*d;

	d = (t_data *)param;
	if (key == KEY_W)
		d->w = 0;
	if (key == KEY_A)
		d->a = 0;
	if (key == KEY_S)
		d->s = 0;
	if (key == KEY_D)
		d->d = 0;
	if (key == KEY_LEFT)
		d->left = 0;
	if (key == KEY_RIGHT)
		d->right = 0;
	if (key == KEY_UP)
		d->up = 0;
	if (key == KEY_DOWN)
		d->down = 0;
	return (0);
}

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
