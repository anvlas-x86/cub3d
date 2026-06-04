/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_rays.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <vlasov.andrii@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 20:30:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/04 21:19:43 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static void	select_closest_hit(t_ray *ry)
{
	ry->is_vert = 0;
	if (ry->dis_v < ry->dis_h)
	{
		ry->rx = ry->vx;
		ry->ry = ry->vy;
		ry->dis_h = ry->dis_v;
		ry->is_vert = 1;
	}
	else
	{
		ry->rx = ry->hx;
		ry->ry = ry->hy;
	}
}

/* ************************************************************************** */
/*  calculate_rays                                                            */
/*                                                                            */
/*  Iterates through all 120 rays, calculating the angle for each, and then   */
/*  checks for both vertical and horizontal wall collisions. It selects the   */
/*  closer hit distance, updates the ray's final position and flags whether   */
/*  it was a vertical or horizontal intersection.                             */
/* ************************************************************************** */
void	calculate_rays(t_data *d)
{
	int		ray_n;
	t_ray	*ry;

	ray_n = 0;
	while (ray_n < 120)
	{
		ry = &d->rays[ray_n];
		ry->r = ray_n;
		ry->ra = fix_ang((int)(d->pa + 40 - ray_n * 80.0 / 120.0));
		check_vertical_lines(d, ry);
		check_horizontal_lines(d, ry);
		select_closest_hit(ry);
		ray_n++;
	}
}
