/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_casting.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <vlasov.andrii@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 20:30:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/04 21:19:43 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  init_vert_intersection                                                    */
/*                                                                            */
/*  Computes the initial vertical intersection point for the ray based on     */
/*  its angle. Sets the starting ray position, step increments, and depth     */
/*  counter. Handles left-facing, right-facing, and vertical ray cases.       */
/* ************************************************************************** */
static void	init_vert_intersection(t_data *d, t_ray *ry, t_cast *c)
{
	double	ang;

	ang = deg_to_rad(ry->ra);
	c->dof = 0;
	c->tan_v = tan(ang);
	if (cos(ang) > 0.001)
	{
		c->rx = (((int)d->px >> 6) << 6) + 64;
		c->ry = (d->px - c->rx) * c->tan_v + d->py;
		c->xo = 64;
		c->yo = -c->xo * c->tan_v;
	}
	else if (cos(ang) < -0.001)
	{
		c->rx = (((int)d->px >> 6) << 6) - 0.0001;
		c->ry = (d->px - c->rx) * c->tan_v + d->py;
		c->xo = -64;
		c->yo = -c->xo * c->tan_v;
	}
	else
	{
		c->rx = d->px;
		c->ry = d->py;
		c->dof = 80;
	}
}

/* ************************************************************************** */
/*  cast_vert_ray                                                             */
/*                                                                            */
/*  Steps through vertical grid intersections until a wall is hit or the     */
/*  maximum depth is reached. Updates the ray's vertical hit distance when    */
/*  a wall is found. Continues stepping along the ray direction otherwise.    */
/* ************************************************************************** */
static void	cast_vert_ray(t_data *d, t_ray *ry, t_cast *c)
{
	while (c->dof < 80)
	{
		c->mx = (int)c->rx >> 6;
		c->my = (int)c->ry >> 6;
		if (c->mx >= 0 && c->mx < d->map_w
			&& c->my >= 0 && c->my < d->map_h
			&& d->map[c->my][c->mx] == '1')
		{
			ry->dis_v = cos(deg_to_rad(ry->ra)) * (c->rx - d->px)
				- sin(deg_to_rad(ry->ra)) * (c->ry - d->py);
			c->dof = 80;
		}
		else
		{
			c->rx += c->xo;
			c->ry += c->yo;
			c->dof++;
		}
	}
}

/* ************************************************************************** */
/*  check_vertical_lines                                                      */
/*                                                                            */
/*  Performs vertical raycasting for a single ray. Initializes the ray's      */
/*  vertical intersection, steps through the grid, and stores the final hit   */
/*  coordinates. Used to determine the closest vertical wall collision.       */
/* ************************************************************************** */
void	check_vertical_lines(t_data *d, t_ray *ry)
{
	t_cast		c;

	ry->dis_v = 1000000;
	init_vert_intersection(d, ry, &c);
	cast_vert_ray(d, ry, &c);
	ry->vx = c.rx;
	ry->vy = c.ry;
}

/* ************************************************************************** */
/*  init_horiz_intersection                                                   */
/*                                                                            */
/*  Computes the initial horizontal intersection point for the ray based on   */
/*  its angle. Sets the starting coordinates, step increments, and depth      */
/*  counter. Handles upward, downward, and perfectly horizontal ray cases.    */
/* ************************************************************************** */
static void	init_horiz_intersection(t_data *d, t_ray *ry, t_cast *c)
{
	double	ang;

	ang = deg_to_rad(ry->ra);
	c->dof = 0;
	c->tan_v = 1.0 / tan(ang);
	if (sin(ang) > 0.001)
	{
		c->ry = (((int)d->py >> 6) << 6) - 0.0001;
		c->rx = (d->py - c->ry) * c->tan_v + d->px;
		c->yo = -64;
		c->xo = -c->yo * c->tan_v;
	}
	else if (sin(ang) < -0.001)
	{
		c->ry = (((int)d->py >> 6) << 6) + 64;
		c->rx = (d->py - c->ry) * c->tan_v + d->px;
		c->yo = 64;
		c->xo = -c->yo * c->tan_v;
	}
	else
	{
		c->rx = d->px;
		c->ry = d->py;
		c->dof = 80;
	}
}

/* ************************************************************************** */
/*  cast_horiz_ray                                                            */
/*                                                                            */
/*  Steps through horizontal grid intersections until a wall is hit or the    */
/*  depth limit is reached. Updates the ray's horizontal hit distance when    */
/*  a wall is detected. Continues advancing the ray along its step offsets.   */
/* ************************************************************************** */
static void	cast_horiz_ray(t_data *d, t_ray *ry, t_cast *c)
{
	while (c->dof < 80)
	{
		c->mx = (int)c->rx >> 6;
		c->my = (int)c->ry >> 6;
		if (c->mx >= 0 && c->mx < d->map_w
			&& c->my >= 0 && c->my < d->map_h
			&& d->map[c->my][c->mx] == '1')
		{
			c->dof = 80;
			ry->dis_h = cos(deg_to_rad(ry->ra)) * (c->rx - d->px)
				- sin(deg_to_rad(ry->ra)) * (c->ry - d->py);
		}
		else
		{
			c->rx += c->xo;
			c->ry += c->yo;
			c->dof++;
		}
	}
}

/* ************************************************************************** */
/*  check_horizontal_lines                                                    */
/*                                                                            */
/*  Performs horizontal raycasting for the given ray. Initializes the first   */
/*  horizontal intersection, steps through the grid, and stores the final     */
/*  hit coordinates. Determines the closest horizontal wall collision.        */
/* ************************************************************************** */
void	check_horizontal_lines(t_data *d, t_ray *ry)
{
	t_cast	c;

	ry->dis_h = 1000000;
	init_horiz_intersection(d, ry, &c);
	cast_horiz_ray(d, ry, &c);
	ry->hx = c.rx;
	ry->hy = c.ry;
}
