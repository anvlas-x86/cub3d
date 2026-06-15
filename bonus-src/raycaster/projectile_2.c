/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projectile_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/16 00:26:50 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/16 00:35:11 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

/* ************************************************************************** */
/*  get_rotated_uv                                                            */
/*                                                                            */
/*  Calculates rotated UV texture coordinates for a given screen pixel to     */
/*  apply a spinning visual effect to the projectile.                         */
/*                                                                            */
/*  Variables:                                                                */
/*  cos_a: Cosine of the rotation angle for the UV transformation.            */
/*  sin_a: Sine of the rotation angle for the UV transformation.              */
/*  uv: The calculated, rotated UV coordinates returned by the function.      */
/* ************************************************************************** */
t_uv	get_rotated_uv(int x, int y, t_rect rt, float angle)
{
	float	cos_a;
	float	sin_a;
	t_uv	uv;

	cos_a = cos(deg_to_rad(angle));
	sin_a = sin(deg_to_rad(angle));
	uv.u = (float)(x - rt.x) / rt.w - 0.5f;
	uv.v = (float)(y - rt.y) / rt.h - 0.5f;
	uv = (t_uv){cos_a * uv.u - sin_a * uv.v + 0.5f,
		sin_a * uv.u + cos_a * uv.v + 0.5f};
	return (uv);
}
