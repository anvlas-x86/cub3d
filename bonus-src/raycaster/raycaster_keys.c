/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_keys.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 11:18:26 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/15 23:39:25 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static void	handle_esc(t_data *d)
{
	mlx_loop_end(d->mlx);
}

int	handle_space( void *param)
{
	t_data	*d;

	d = (t_data *)param;
	d->proj.x = d->px;
	d->proj.y = d->py;
	d->proj.dx = d->pdx;
	d->proj.dy = d->pdy;
	d->proj.dist = 0;
	d->proj.active = 1;
	return (0);
}

int	handle_keydown(int key, void *param)
{
	t_data	*d;

	d = (t_data *)param;
	if (key == KEY_ESC)
		handle_esc(d);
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
	if (key == KEY_SPACE && !d->proj.active)
		handle_space(d);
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

int	handle_mouse_move(int x, int y, void *param)
{
	t_data	*d;
	int		delta_x;

	(void)y;
	d = (t_data *)param;
	if (!d->mouse_active)
	{
		d->mouse_x_prev = x;
		d->mouse_active = 1;
		return (0);
	}
	delta_x = x - d->mouse_x_prev;
	d->mouse_x_prev = x;
	d->p_ang = fix_ang(d->p_ang - delta_x * 0.3f);
	d->pdx = cos(deg_to_rad(d->p_ang));
	d->pdy = -sin(deg_to_rad(d->p_ang));
	return (0);
}
