/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projectile.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/15 14:58:34 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	proj_hits_wall(t_data *d)
{
	int	mx;
	int	my;

	mx = (int)d->proj.x >> 6;
	my = (int)d->proj.y >> 6;
	if (mx < 0 || my < 0 || my >= d->map_h || !d->map[my])
		return (1);
	if (mx >= (int)ft_strlen(d->map[my]))
		return (1);
	return (d->map[my][mx] == '1' || d->map[my][mx] == ' ');
}

void	update_projectile(t_data *d)
{
	float	speed;

	if (!d->proj.active)
		return ;
	speed = 5.0f;
	d->proj.x += d->proj.dx * speed;
	d->proj.y += d->proj.dy * speed;
	d->proj.dist += speed;
	if (proj_hits_wall(d) || d->proj.dist > 2000)
		d->proj.active = 0;
}

void	draw_projectile_2d(t_data *d)
{
	float	scale;
	int		sx;
	int		sy;
	t_rect	rt;

	if (!d->proj.active)
		return ;
	scale = (float)(MINI_SQSZ / MAP_SIZE)/8;
	sx = (d->win_w - (d->map_w * MINI_SQSZ) - 10)
		+ (int)(d->proj.x * scale);
	sy = MINI_TOP + (int)(d->proj.y * scale);
	rt.x = sx - 2;
	rt.y = sy - 2;
	rt.w = 4;
	rt.h = 4;
	fill_rect(d, rt, rgb(1, 0, 0));
}

void	draw_projectile_3d(t_data *d)
{
	float	dx;
	float	dy;
	float	dist;
	float	angle;
	int		screen_x;
	int		size;
	t_rect	rt;

	if (!d->proj.active)
		return ;
	dx = d->proj.x - d->px;
	dy = d->proj.y - d->py;
	dist = sqrt(dx * dx + dy * dy);
	if (dist < 1.0f)
		return ;
	//angle = atan2(-dy, dx) - deg_to_rad(d->p_ang);
	angle = deg_to_rad(d->p_ang) - atan2(-dy, dx);
	while (angle > M_PI)
		angle -= 2 * M_PI;
	while (angle < -M_PI)
		angle += 2 * M_PI;
	if (angle < -deg_to_rad(40) || angle > deg_to_rad(40))
		return ;
	screen_x = (int)((0.5f + angle / deg_to_rad(80)) * d->win_w);
	size = (int)(MAP_SIZE * d->win_h / dist)/8;
	if (size < 1)
		return ;
	rt.x = screen_x - size / 2;
	rt.y = (d->win_h / 2) - (size / 2);
	rt.w = size;
	rt.h = size;
	fill_rect(d, rt, rgb(1, 0.5, 0));
}
