/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:22:03 by adanilov          #+#    #+#             */
/*   Updated: 2026/06/11 10:13:17 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Global debug variable - set to 1 to enable debug output */
bool	g_debug = false;

void	init_texture_data(t_textures *textures)
{
	textures->no_texture = NULL;
	textures->so_texture = NULL;
	textures->we_texture = NULL;
	textures->ea_texture = NULL;
	textures->f_color = -1;
	textures->c_color = -1;
	textures->duplicates = 0;
}

void	init_mlx(t_data *d)
{
	d->mlx = mlx_init();
	if (!d->mlx)
		return ;
	load_textures(d);
	mlx_get_screen_size(d->mlx, &d->win_w, &d->win_h);
	if (d->win_w > 250 || d->win_h > 1080)
	{
		d->win_w = 1200;
		d->win_h = 900;
	}
	d->win = mlx_new_window(d->mlx, d->win_w, d->win_h, "Cube 3D");
	d->img = mlx_new_image(d->mlx, d->win_w, d->win_h);
	d->addr = mlx_get_data_addr(d->img, &d->bits_pp, &d->line_len, &d->endian);
	mlx_hook(d->win, 2, 1L << 0, handle_keydown, d);
	mlx_hook(d->win, 3, 1L << 1, handle_keyup, d);
	mlx_hook(d->win, 17, 0, handle_close, d);
	mlx_loop_hook(d->mlx, render_frame, d);
	mlx_loop(d->mlx);
}

void	free_after_close(t_data *d)
{
	mlx_destroy_image(d->mlx, d->img);
	mlx_destroy_window(d->mlx, d->win);
	free_map(d);
	free_textures(&(d->textures));
	free_textures_img(d);
	mlx_destroy_display(d->mlx);
	free(d->mlx);
	free(d);
}

int	parse_and_validate(int fd, t_data *d)
{
	parsing(fd, d);
	if (!data_validation(d))
	{
		free_map(d);
		free_textures(&(d->textures));
		free(d);
		return (0);
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_data		*d;
	int			fd;

	if (!is_argument_provided(ac, av) || !is_file_valid(av[1]))
		return (1);
	fd = open(av[1], O_RDONLY);
	if (!is_file_exist(fd))
		return (1);
	d = malloc(sizeof(t_data));
	if (!d)
		return (1);
	ft_memset(d, 0, sizeof(t_data));
	init_texture_data(&(d->textures));
	if (!parse_and_validate(fd, d))
		return (1);
	d->map_h = d->rows;
	d->map_w = d->row_len;
	init_player(d);
	d->pdx = cos(deg_to_rad((int)d->pa));
	d->pdy = -sin(deg_to_rad((int)d->pa));
	init_mlx(d);
	free_after_close(d);
	return (0);
}
