/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_render.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <vlasov.andrii@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 20:30:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/04 22:27:51 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	draw_sky_and_floor(t_data *d)
{
	fill_rect(d, (t_rect){0, 0, d->win_w, d->win_h / 2}, d->textures.c_color);
	fill_rect(d, (t_rect){0, d->win_h / 2, d->win_w, d->win_h / 2},
		d->textures.f_color);
}

/* ************************************************************************** */
/*  draw_strip                                                                */
/*                                                                            */
/*  Draws a single vertical strip (column) of the 3D scene. It calculates     */
/*  the vertical offset and height for the strip based on the ray's distance  */
/*  and the window dimensions, then fills the corresponding pixels with the   */
/*  specified color.                                                          */
/* ************************************************************************** */
void	draw_strip(t_data *d, t_rect rt, int col)
{
	int	i;
	int	line_off;
	int	xw;

	line_off = (d->win_h / 2) - (rt.h >> 1);
	i = line_off;
	while (i < line_off + rt.h)
	{
		xw = 0;
		while (xw < rt.w)
		{
			put_pixel(d, rt.x + xw, i, col);
			xw++;
		}
		if (g_debug)
		{
			mlx_put_image_to_window(d->mlx, d->win, d->img, 0, 0);
			usleep(100);
		}
		i++;
	}
}

static t_texture_img	*get_wall_texture(t_data *d, int wall_dir)
{
	if (wall_dir == WALL_NORTH)
		return (&d->textures.no_img);
	else if (wall_dir == WALL_SOUTH)
		return (&d->textures.so_img);
	else if (wall_dir == WALL_EAST)
		return (&d->textures.ea_img);
	else if (wall_dir == WALL_WEST)
		return (&d->textures.we_img);
	return (NULL);
}

static void	draw_textured_strip(t_data *d, t_ray *ry, int ray_n, int lh)
{
	t_texture_img	*tex;
	t_rect		rt;
	int			i;
	int			line_off;
	int			xw;
	float		u;
	float		v;
	int			col;

	tex = get_wall_texture(d, ry->wall_dir);
	u = 0;
	if (ry->is_vert)
		u = fmod(ry->ry / 64.0, 1.0);
	else
		u = fmod(ry->rx / 64.0, 1.0);
	if (u < 0)
		u += 1.0;
	rt.x = (ray_n * d->win_w) / 120;
	rt.y = 0;
	rt.w = ((ray_n + 1) * d->win_w) / 120 - rt.x;
	rt.h = lh;
	line_off = (d->win_h / 2) - (rt.h >> 1);
	i = line_off;
	while (i < line_off + rt.h)
	{
		v = (float)(i - line_off) / lh;
		xw = 0;
		while (xw < rt.w)
		{
			col = sample_texture(tex, u, v);
			put_pixel(d, rt.x + xw, i, col);
			xw++;
		}
		if (g_debug)
		{
			mlx_put_image_to_window(d->mlx, d->win, d->img, 0, 0);
			usleep(100);
		}
		i++;
	}
}

static void	draw_ray_strip(t_data *d, int ray_n, t_ray *ry)
{
	int		den;
	int		lh;

	den = (int)(ry->dis_h * cos(deg_to_rad(fix_ang((int)(d->pa - ry->ra)))));
	if (den <= 0)
		den = 1;
	lh = (MAP_SIZE * d->win_h) / den;
	if (lh > d->win_h)
		lh = d->win_h;
	draw_textured_strip(d, ry, ray_n, lh);
}

/* ************************************************************************** */
/*  draw_3d_scene                                                             */
/*                                                                            */
/*  Renders the complete 3D scene by iterating through all rays. It performs  */
/*  a perspective correction, calculates the strip height, determines the     */
/*  strip color (differentiating between vertical and horizontal hits), and   */
/*  draws each strip to create the final 3D view.                             */
/* ************************************************************************** */
void	draw_3d_scene(t_data *d)
{
	int	ray_n;

	draw_sky_and_floor(d);
	mlx_put_image_to_window(d->mlx, d->win, d->img, 0, 0);
	ray_n = 0;
	while (ray_n < 120)
	{
		draw_ray_strip(d, ray_n, &d->rays[ray_n]);
		if (g_debug)
			usleep(1000);
		ray_n++;
	}
}

/* ************************************************************************** */
/*  render_frame                                                              */
/*                                                                            */
/*  The main rendering loop. It updates the player's position, clears the     */
/*  screen, calculates all rays, draws the 3D scene, and then overlays the    */
/*  2D minimap. This function is called repeatedly to create the animation.   */
/* ************************************************************************** */
int	render_frame(void *param)
{
	t_data	*d;

	d = (t_data *)param;
	update_player(d);
	fill_rect(d, (t_rect){0, 0, d->win_w, d->win_h}, rgb(0.3, 0.3, 0.3));
	calculate_rays(d);
	draw_3d_scene(d);
	draw_map_2d(d);
	draw_rays_2d(d);
	draw_player_2d(d);
	mlx_put_image_to_window(d->mlx, d->win, d->img, 0, 0);
	return (0);
}
