/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projectile.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/16 00:44:28 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  proj_hits_wall                                                            */
/*                                                                            */
/*  Checks if the projectile has hit a wall or is out of bounds. Returns 1    */
/*  if the projectile hits a wall ('1') or empty space (' '), otherwise 0.    */
/*                                                                            */
/*  Variables:                                                                */
/*  mx: The x-coordinate of the map grid where the projectile is located.     */
/*  my: The y-coordinate of the map grid where the projectile is located.     */
/*  cell: The character at the map grid cell (mx, my).                        */
/* ************************************************************************** */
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

/* ************************************************************************** */
/*  update_projectile                                                         */
/*                                                                            */
/*  Updates the projectile's position, distance, and rotation angle over      */
/*  time if it is active. Deactivates it if it hits a wall or travels         */
/*  too far.                                                                  */
/*                                                                            */
/*  Variables:                                                                */
/*  speed: The movement speed of the projectile per frame.                    */
/* ************************************************************************** */
void	update_projectile(t_data *d)
{
	float	speed;
	float	rot_speed;

	if (!d->proj.active)
		return ;
	speed = 7.0f;
	rot_speed = 7.0f;
	d->proj.angle = fix_ang(d->proj.angle + rot_speed);
	d->proj.x += d->proj.dx * speed;
	d->proj.y += d->proj.dy * speed;
	d->proj.dist += speed;
	if (proj_hits_wall(d) || d->proj.dist > 2000)
		d->proj.active = 0;
}

/* ************************************************************************** */
/*  get_proj_screen_pos                                                       */
/*                                                                            */
/*  Calculates the screen position and size of the projectile for rendering.  */
/*  Returns 1 if visible on screen and size >= 1, otherwise 0.                */
/*                                                                            */
/*  Variables:                                                                */
/*  dx: Horizontal distance between the projectile and the player.            */
/*  dy: Vertical distance between the projectile and the player.              */
/*  dist: Euclidean distance between the projectile and the player.           */
/*  angle: Angle of the projectile relative to player's viewing direction.    */
/* ************************************************************************** */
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

/* ************************************************************************** */
/*  draw_proj_textured                                                        */
/*                                                                            */
/*  Renders the textured projectile onto the screen within a bounding box.    */
/*  Applies rotated UV coordinates and ignores specific background colors.    */
/*                                                                            */
/*  Variables:                                                                */
/*  x: The current horizontal screen coordinate being drawn.                  */
/*  y: The current vertical screen coordinate being drawn.                    */
/*  uv: The rotated texture coordinates for the current screen pixel.         */
/*  color: The color sampled from the projectile texture at uv coordinates.   */
/* ************************************************************************** */
static void	draw_proj_textured(t_data *d, t_rect rt)
{
	int		x;
	int		y;
	t_uv	uv;
	int		color;

	y = rt.y;
	while (y < rt.y + rt.h)
	{
		x = rt.x;
		while (x < rt.x + rt.w)
		{
			uv = get_rotated_uv(x, y, rt, d->proj.angle);
			if (uv.u >= 0 && uv.u <= 1 && uv.v >= 0 && uv.v <= 1)
				color = sample_texture(&d->proj_img, uv.u, uv.v);
			else
				color = 0;
			if (color != 0x000000 && color != 0x1C1B22)
				put_pixel(d, x, y, color);
			x++;
		}
		y++;
	}
}

/* ************************************************************************** */
/*  draw_projectile_3d                                                        */
/*                                                                            */
/*  Main function for rendering the 3D projectile. Computes its screen        */
/*  bounding box and calls the texture drawing function if it is active.      */
/*                                                                            */
/*  Variables:                                                                */
/*  screen_x: The horizontal center coordinate of the projectile on screen.   */
/*  size: The computed width and height of the projectile on the screen.      */
/*  rt: A rectangle struct defining the screen boundaries of the projectile.  */
/* ************************************************************************** */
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
