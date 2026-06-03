/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 20:26:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/03 14:00:41 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 32
# endif

# include "../../libft/libft.h"
# include "mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* Key codes (Linux X11) */
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

/* Map settings */
# define MAP_SIZE 64
# define MINI_S 16
# define MINI_Y 10

/* Map flag names */
# define PARSED 0
# define END 1

/* Message colors */
# define COLOR_RED "\033[0;31m"
# define COLOR_RESET "\033[0m"

/* Helper structs */
typedef struct s_rect
{
	int			x;
	int			y;
	int			w;
	int			h;
}				t_rect;

typedef struct s_line
{
	int			x0;
	int			y0;
	int			x1;
	int			y1;
}				t_line;

/* Raycasting helper structure */
typedef struct s_ray
{
	int			r;
	float		ra;
	float		vx;
	float		vy;
	float		hx;
	float		hy;
	float		dis_v;
	float		dis_h;
	float		rx;
	float		ry;
	int			is_vert;
}				t_ray;

typedef struct s_textures
{
	char		*no_texture;
	char		*so_texture;
	char		*we_texture;
	char		*ea_texture;
	int			f_color;
	int			c_color;
	int			duplicates;
}				t_textures;

/* Main data structure */
typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bpp;
	int			ll;
	int			endian;
	int			win_w;
	int			win_h;
	float		px;
	float		py;
	float		pdx;
	float		pdy;
	float		pa;
	char		*map_str;
	char		**map;
	int			map_w;
	int			map_h;
	int			rows;
	int			row_len;
	t_textures	textures;
	t_ray		rays[120];
	int			w;
	int			a;
	int			s;
	int			d;
	int			left;
	int			right;
}				t_data;

/* Utils (raycaster_utils.c) */
float			deg_to_rad(int a);
int				fix_ang(int a);
int				rgb(float r, float g, float b);
void			put_pixel(t_data *d, int x, int y, int color);

/* 2D Functions (raycaster_2d.c) */
void			draw_line(t_data *d, t_line ln, int color);
void			fill_rect(t_data *d, t_rect rt, int color);
void			draw_map_2d(t_data *d);
void			draw_player_2d(t_data *d);
void			draw_rays_2d(t_data *d);

/* 3D/Logic Functions (raycaster_3d.c) */
void			calculate_rays(t_data *d);
void			draw_sky_and_floor(t_data *d);
void			draw_3d_scene(t_data *d);
void			check_vertical_lines(t_data *d, t_ray *ry);
void			check_horizontal_lines(t_data *d, t_ray *ry);

int				handle_keydown(int key, void *param);
int				handle_keyup(int key, void *param);
int				handle_close(void *param);
void			init_player(t_data *d);
int				render_frame(void *param);
void			update_player(t_data *d);

/* Parsing (resources/parsing/...) */
char			*skip_spaces(char *str);
void			trim_trailing_spaces(char *line);
int				is_rgb(char *str);
int				print_error(char *msg);
char			*get_file_extension(char *path);

void			free_map(t_data *data);
void			parse_textures(char *line, t_textures *textures);
void			free_textures(t_textures *textures);
void			parse_map(t_data *data);
char			*get_next_line(int fd);
int				parsing(int fd, t_data *data);

// ....Parsing validation
int				data_validation(t_data *data);
int				is_texture_path_valid(char *path);
int				is_map(char *line);
int				is_map_valid(char **map, int rows);
int				is_single_player(char **map, int rows);
int				is_map_too_small(char **map, int rows);

#endif
