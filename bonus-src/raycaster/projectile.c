/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projectile.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/15 23:57:32 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

// its simple collision detection with walls
// returns 1 if projectile hits wall, 0 otherwise
static int	proj_hits_wall(t_data *d)
{
	int		mx;
	int		my;
	char	cell;

	mx = (int)d->proj.x >> 6;
	my = (int)d->proj.y >> 6;
	if (mx < 0 || my < 0 || my >= d->map_h || !d->map[my])
		return (1);
	if (mx >= (int)ft_strlen(d->map[my]))
		return (1);
	cell = d->map[my][mx];
	if (cell == '1' || cell == ' ')
		return (1);
	return (0);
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

static int	get_proj_screen_pos(t_data *d, int *screen_x, int *size)
{
	float	dx;
	float	dy;
	float	dist;
	float	angle;

	dx = d->proj.x - d->px;
	dy = d->proj.y - d->py;
	dist = sqrt(dx * dx + dy * dy);
	if (dist < 1.0f)
		return (0);
	angle = deg_to_rad(d->p_ang) - atan2(-dy, dx);
	while (angle > M_PI)
		angle -= 2 * M_PI;
	while (angle < -M_PI)
		angle += 2 * M_PI;
	if (angle < -deg_to_rad(40) || angle > deg_to_rad(40))
		return (0);
	*screen_x = (int)((0.5f + angle / deg_to_rad(80)) * d->win_w);
	*size = (int)(MAP_SIZE * d->win_h / dist) / 8;
	return (*size >= 1);
}

static void	draw_proj_textured(t_data *d, t_rect rt)
{
	int		x;
	int		y;
	float	u;
	float	v;
	int		color;

	y = rt.y;
	while (y < rt.y + rt.h)
	{
		x = rt.x;
		while (x < rt.x + rt.w)
		{
			u = (float)(x - rt.x) / rt.w;
			v = (float)(y - rt.y) / rt.h;
			color = sample_texture(&d->proj_img, u, v);
			if (color != 0x000000 && color != 0x1C1B22)
				put_pixel(d, x, y, color);
			x++;
		}
		y++;
	}
}

void	draw_projectile_3d(t_data *d)
{
	int		screen_x;
	int		size;
	t_rect	rt;

	if (!d->proj.active)
		return ;
	if (!get_proj_screen_pos(d, &screen_x, &size))
		return ;
	rt.x = screen_x - size / 2;
	rt.y = (d->win_h / 2) - (size / 2);
	rt.w = size;
	rt.h = size;
	draw_proj_textured(d, rt);
}
