/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_keys.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 11:18:26 by anvlasov          #+#    #+#             */
/*   Updated: 2026/05/22 11:23:27 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static void	handle_esc(t_data *d)
{
	mlx_destroy_image(d->mlx, d->img);
	mlx_destroy_window(d->mlx, d->win);
	exit(0);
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
