/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_center.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 13:08:12 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/12 13:09:23 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	recenter_mouse(t_data *d)
{
	mlx_mouse_move(d->mlx, d->win, d->win_w / 2, d->win_h / 2);
	d->mouse_x_prev = d->win_w / 2;
}
