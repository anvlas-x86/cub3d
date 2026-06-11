/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_casting.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 20:30:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/10 23:31:17 by anvlasov         ###   ########.fr       */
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
			if (cos(deg_to_rad(ry->ra)) > 0)
				ry->wall_dir = WALL_EAST;
			else
				ry->wall_dir = WALL_WEST;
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
			if (sin(deg_to_rad(ry->ra)) > 0)
				ry->wall_dir = WALL_NORTH;
			else
				ry->wall_dir = WALL_SOUTH;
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
/*  check_all_lines                                                           */
/*                                                                            */
/*  Performs both vertical and horizontal raycasting for a single ray.        */
/*  Initializes intersections, steps through the grid, and stores final hit   */
/*  coordinates for both directions. Used to determine wall collisions.       */
/* ************************************************************************** */
void	check_all_lines(t_data *d, t_ray *ry)
{
	t_cast		c;
	int			vert_dir;

	ry->dis_v = 1000000;
	init_vert_intersection(d, ry, &c);
	cast_vert_ray(d, ry, &c);
	ry->vx = c.rx;
	ry->vy = c.ry;
	vert_dir = ry->wall_dir;
	
	ry->dis_h = 1000000;
	init_horiz_intersection(d, ry, &c);
	cast_horiz_ray(d, ry, &c);
	ry->hx = c.rx;
	ry->hy = c.ry;
	if (ry->dis_v < ry->dis_h)
		ry->wall_dir = vert_dir;
}
