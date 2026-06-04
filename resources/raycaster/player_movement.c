/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <vlasov.andrii@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 10:20:45 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/04 21:29:12 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  is_wall                                                                   */
/*                                                                            */
/*  Checks if the given map coordinates (x, y) correspond to a wall or        */
/*  an empty space outside the map boundaries. Returns 1 if it is a wall,     */
/*  otherwise returns 0.                                                      */
/* ************************************************************************** */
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

/* ************************************************************************** */
/*  is_safe                                                                   */
/*                                                                            */
/*  Determines if a given position is safe for the player to move into by     */
/*  checking the four corners of a bounding box around the player. It uses    */
/*  a specified offset (os) as the collision distance to the walls.           */
/* ************************************************************************** */
static int	is_safe(t_data *d, float x, float y)
{
	int	ofset;

	ofset = 10;
	if (!is_wall(d, x - ofset, y - ofset)
		&& !is_wall(d, x + ofset, y - ofset)
		&& !is_wall(d, x - ofset, y + ofset)
		&& !is_wall(d, x + ofset, y + ofset))
		return (1);
	return (0);
}

/* ************************************************************************** */
/*  apply_rotation                                                            */
/*                                                                            */
/*  Updates the player's viewing angle based on left or right rotation        */
/*  input. Recalculates the player's directional vector components (pdx, pdy) */
/*  using trigonometric functions based on the new angle.                     */
/* ************************************************************************** */
static void	apply_rotation(t_data *d)
{
	if (d->left)
		d->pa = fix_ang((int)(d->pa + 1.5));
	if (d->right)
		d->pa = fix_ang((int)(d->pa - 1.5));
	d->pdx = cos(deg_to_rad((int)d->pa));
	d->pdy = -sin(deg_to_rad((int)d->pa));
}

/* ************************************************************************** */
/*  calc_movement                                                             */
/*                                                                            */
/*  Calculates the proposed movement deltas (nx, ny) based on the current     */
/*  active movement keys (W, A, S, D, or arrows) and the player's current     */
/*  directional vector. Handles forward, backward, and strafing movements.    */
/* ************************************************************************** */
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

/* ************************************************************************** */
/*  update_player                                                             */
/*                                                                            */
/*  Main entry point for player movement logic. Applies rotation, calculates  */
/*  the proposed new position, and independently applies movement along the   */
/*  X and Y axes if the target positions are safe (wall collision handling).  */
/* ************************************************************************** */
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
