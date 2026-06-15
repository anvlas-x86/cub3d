/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_textures.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 22:00:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/15 22:48:09 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  load_texture_img								#!/bin/bash
# Usage: ./mirror_to_bonus.sh <commit-hash>
git show "$1" \
  | sed 's|a/src/|a/bonus-src/|g; s|b/src/|b/bonus-src/|g' \
  | git apply
						  */
/*                                                                            */
/*  Loads a single XPM texture file into memory. Allocates and initializes    */
/*  the texture image structure with pixel data from the file path provided.  */
/*  Returns texture_img structure.                                            */
/* ************************************************************************** */
static t_tex_img	load_texture_img(void *mlx, char *path)
{
	t_tex_img		tex;
	int				width;
	int				height;

	tex.img = mlx_xpm_file_to_image(mlx, path, &width, &height);
	tex.width = width;
	tex.height = height;
	if (!tex.img)
	{
		tex.addr = NULL;
		return (tex);
	}
	tex.addr = mlx_get_data_addr(tex.img, &tex.bits_pp,
			&tex.line_len, &tex.endian);
	return (tex);
}

/* ************************************************************************** */
/*  sample_texture                                                            */
/*                                                                            */
/*  Samples a color from a texture at normalized coordinates (u, v).         */
/*  Both u and v should be in range [0.0, 1.0]. Returns the pixel color      */
/*  at the given position, or black (0) if texture is not loaded.            */
/* ************************************************************************** */
int	sample_texture(t_tex_img *tex, float u, float v)
{
	int	x;
	int	y;
	int	offset;
	int	color;

	if (!tex || !tex->addr || tex->width <= 0 || tex->height <= 0)
		return (0);
	x = (int)(u * (tex->width - 1)) % tex->width;
	y = (int)(v * (tex->height - 1)) % tex->height;
	if (x < 0)
		x = 0;
	if (y < 0)
		y = 0;
	offset = y * tex->line_len + x * (tex->bits_pp / 8);
	color = *(int *)(tex->addr + offset);
	return (color);
}

/* ************************************************************************** */
/*  load_textures                                                             */
/*                                                                            */
/*  Loads all four directional textures (North, South, East, West) from      */
/*  the paths specified in the texture configuration. Stores the loaded       */
/*  image data for later sampling during rendering.                          */
/* ************************************************************************** */
void	load_textures(t_data *d)
{
	if (d->textures.no_texture)
		d->textures.no_img = load_texture_img(d->mlx, d->textures.no_texture);
	if (d->textures.so_texture)
		d->textures.so_img = load_texture_img(d->mlx, d->textures.so_texture);
	if (d->textures.we_texture)
		d->textures.we_img = load_texture_img(d->mlx, d->textures.we_texture);
	if (d->textures.ea_texture)
		d->textures.ea_img = load_texture_img(d->mlx, d->textures.ea_texture);
	d->proj_img = load_texture_img(d->mlx, "./textures/paper_ball.xpm");
}

/* ************************************************************************** */
/*  free_textures_img                                                         */
/*                                                                            */
/*  Frees all loaded texture images from memory. Destroys the MLX image      */
/*  structures to prevent memory leaks.                                       */
/* ************************************************************************** */
void	free_textures_img(t_data *d)
{
	if (d->textures.no_img.img)
		mlx_destroy_image(d->mlx, d->textures.no_img.img);
	if (d->textures.so_img.img)
		mlx_destroy_image(d->mlx, d->textures.so_img.img);
	if (d->textures.we_img.img)
		mlx_destroy_image(d->mlx, d->textures.we_img.img);
	if (d->textures.ea_img.img)
		mlx_destroy_image(d->mlx, d->textures.ea_img.img);
	if (d->proj_img.img)
		mlx_destroy_image(d->mlx, d->proj_img.img);
}
