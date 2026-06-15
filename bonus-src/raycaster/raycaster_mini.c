/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_mini.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adanilov <adanilov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 20:16:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/12 10:08:23 by adanilov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * This file mostly handles drawing minimap and rays on it
 */
#include "../../cub3d.h"

/* ************************************************************************** */
/*  get_step                                                                  */
/*                                                                            */
/*  Helper function for Bresenham's line algorithm. Determines the direction  */
/*  of the step (positive or negative) based on the start and end points.     */
/* ************************************************************************** */
static void	get_step(int p0, int p1, int *s)
{
	if (p0 < p1)
		*s = 1;
	else
		*s = -1;
}

/* ************************************************************************** */
/*  draw_line                                                                 */
/*                                                                            */
/*  Draws a line on the screen using Bresenham's line algorithm. It uses      */
/*  an integer array (v) to avoid exceeding the maximum variables limit.      */
/* ************************************************************************** */
void	draw_line(t_data *d, t_line ln, int color)
{
	int	v[6];

	v[0] = abs(ln.x1 - ln.x0);
	v[1] = -abs(ln.y1 - ln.y0);
	get_step(ln.x0, ln.x1, &v[2]);
	get_step(ln.y0, ln.y1, &v[3]);
	v[4] = v[0] + v[1];
	while (1)
	{
		put_pixel(d, ln.x0, ln.y0, color);
		if (ln.x0 == ln.x1 && ln.y0 == ln.y1)
			break ;
		v[5] = 2 * v[4];
		if (v[5] >= v[1])
		{
			v[4] += v[1];
			ln.x0 += v[2];
		}
		if (v[5] <= v[0])
		{
			v[4] += v[0];
			ln.y0 += v[3];
		}
	}
}

/* ************************************************************************** */
/*  draw_map_2d                                                               */
/*                                                                            */
/*  Renders the 2D map overlay (minimap). Iterates through the map grid       */
/*  and draws scaled squares indicating walls (white) and empty space (black).*/
/* ************************************************************************** */
void	draw_map_2d(t_data *d)
{
	int		x;
	int		y;
	t_rect	rt;

	y = 0;
	while (y < d->map_h)
	{
		x = 0;
		while (x < d->map_w)
		{
			rt.x = (d->win_w - (d->map_w * MINI_SQSZ) - 10) + x * MINI_SQSZ;
			rt.y = MINI_TOP + y * MINI_SQSZ;
			rt.w = MINI_SQSZ - 1;
			rt.h = MINI_SQSZ - 1;
			if (d->map[y][x] == '1')
				fill_rect(d, rt, rgb(1, 1, 1));
			else
				fill_rect(d, rt, rgb(0, 0, 0));
			x++;
		}
		y++;
	}
}

/* ************************************************************************** */
/*  draw_player_2d                                                            */
/*                                                                            */
/*  Renders the player's position and view direction on the 2D minimap.       */
/*  Calculates scaling, draws a small rectangle for the player, and plots     */
/*  a directional line to indicate the current viewing angle.                 */
/* ************************************************************************** */
void	draw_player_2d(t_data *d)
{
	int		col;
	t_line	ln;
	float	scale;

	scale = (float)MINI_SQSZ / MAP_SIZE;
	col = rgb(1, 1, 0);
	fill_rect(d, (t_rect){(d->win_w - (d->map_w * MINI_SQSZ) - 10) + (int)(d->px
			* scale) - 2, MINI_TOP + (int)(d->py * scale) - 2, 4, 4}, col);
	ln.x0 = (d->win_w - (d->map_w * MINI_SQSZ) - 10) + (int)(d->px * scale);
	ln.y0 = MINI_TOP + (int)(d->py * scale);
	ln.x1 = ln.x0 + (int)(d->pdx * 10);
	ln.y1 = ln.y0 + (int)(d->pdy * 10);
	draw_line(d, ln, col);
}

/* ************************************************************************** */
/*  draw_rays_2d                                                              */
/*                                                                            */
/*  Draws the projected rays on the 2D minimap. Iterates through the ray      */
/*  array and renders a line from the player's position to each ray's hit     */
/*  coordinates, properly scaled to fit the minimap.                          */
/* ************************************************************************** */
void	draw_rays_2d(t_data *d)
{
	int		r;
	float	scale;
	t_ray	*ry;

	scale = (float)MINI_SQSZ / MAP_SIZE;
	r = 0;
	while (r < d->win_w)
	{
		if (r % 10 == 0)
		{
			ry = &d->rays[r];
			draw_line(d, (t_line){(d->win_w - (d->map_w * MINI_SQSZ) - 10)
				+ (int)(d->px * scale), MINI_TOP + (int)(d->py * scale),
				(d->win_w - (d->map_w * MINI_SQSZ) - 10)
				+ (int)(ry->rx * scale),
				MINI_TOP + (int)(ry->ry * scale)}, rgb(0, 0.8, 0));
		}
		r++;
	}
}
