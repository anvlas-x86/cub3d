/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_render_tex.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 22:56:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/11 12:23:15 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  get_wall_texture                                                          */
/*                                                                            */
/*  Returns a pointer to the appropriate texture image structure based on the */
/*  direction of the wall hit by the ray (North, South, East, or West).       */
/* ************************************************************************** */
static t_tex_img	*get_wall_texture(t_data *d, int wall_dir)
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

/* ************************************************************************** */
/*  get_tex_u                                                                 */
/*                                                                            */
/*  Calculates the horizontal texture coordinate (u) based on the exact       */
/*  fractional intersection point of the ray and the wall on the 2D grid.     */
/* ************************************************************************** */
static float	get_tex_u(t_ray *ry)
{
	float	u;

	if (ry->is_vert)
		u = fmod(ry->ry / 64.0, 1.0);
	else
		u = fmod(ry->rx / 64.0, 1.0);
	if (u < 0)
		u += 1.0;
	return (u);
}

/* ************************************************************************** */
/*  draw_strip_pixels                                                         */
/*                                                                            */
/*  Iterates vertically over the screen space allocated for a single wall     */
/*  strip, sampling the corresponding pixel color from the loaded texture     */
/*  and drawing it directly to the image buffer.                              */
/* ************************************************************************** */
static void	draw_strip_pixels(t_data *d, t_tex_img *tex, t_rect *rt, float u)
{
	int		i;
	int		xw;
	float	v;
	int		line_off;

	line_off = (d->win_h / 2) - (rt->h >> 1);
	i = line_off;
	if (i < 0)
		i = 0;
	while (i < line_off + rt->h && i < d->win_h)
	{
		v = (float)(i - line_off) / rt->h;
		xw = 0;
		while (xw < rt->w)
		{
			put_pixel(d, rt->x + xw, i, sample_texture(tex, u, v));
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

/* ************************************************************************** */
/*  draw_textured_strip                                                       */
/*                                                                            */
/*  Prepares the bounding box and horizontal texture coordinate for a single  */
/*  textured wall strip before invoking the vertical pixel rendering loop.    */
/* ************************************************************************** */
void	draw_textured_strip(t_data *d, t_ray *ry, int ray_n, int lh)
{
	t_rect	rt;
	float	u;

	u = get_tex_u(ry);
	rt.x = (ray_n * d->win_w) / d->win_w;
	rt.y = 0;
	rt.w = ((ray_n + 1) * d->win_w) / d->win_w - rt.x;
	rt.h = lh;
	draw_strip_pixels(d, get_wall_texture(d, ry->wall_dir), &rt, u);
}
