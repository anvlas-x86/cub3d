/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 20:26:00 by anvlasov          #+#    #+#             */
/*   Updated: 2026/06/12 22:39:29 by anvlasov         ###   ########.fr       */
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

# define DEBUG true

# include "mlx.h"
# include <stdbool.h>
# include "../../libft/libft.h"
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
# define KEY_UP    65362
# define KEY_DOWN  65364

/* Wall direction constants */
# define WALL_NORTH 0
# define WALL_SOUTH 1
# define WALL_EAST 2
# define WALL_WEST 3

/* Map settings */
# define MAP_SIZE 64
# define MINI_SQSZ 7
# define MINI_TOP 10
# define ENEMY_COUNT 4
/* Mini map enemy dot */
# define ENEMY_DOT_RADIUS 4

/* Window size */
# define WIN_W 1480
# define WIN_H 960

/* Base window size for scaling */
# define WIN_W_BASE 1080
# define WIN_H_BASE 720

/* Map flag names */
# define PARSED 0
# define END 1

/* Message colors */
# define COLOR_RED "\033[0;31m"
# define COLOR_RESET "\033[0m"

/* Helper structs */
typedef struct s_rect
{
	int	x;
	int	y;
	int	w;
	int	h;
}				t_rect;

typedef struct s_line
{
	int	x0;
	int	y0;
	int	x1;
	int	y1;
}				t_line;

typedef struct s_ray
{
	int		r;
	float	ra;
	float	vx;
	float	vy;
	float	hx;
	float	hy;
	float	dis_v;
	float	dis_h;
	float	rx;
	float	ry;
	int		is_vert;
	int		wall_dir;
}			t_ray;

typedef struct s_cast
{
	int		dof;
	int		mx;
	int		my;
	float	rx;
	float	ry;
	float	xo;
	float	yo;
	float	tan_v;
}				t_cast;

typedef struct s_texture_img
{
	void	*img;
	char	*addr;
	int		bits_pp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}				t_tex_img;

typedef struct s_enemy
{
	float	x;
	float	y;
	int		frame;
	double	last_frame_time;
}               t_enemy;

typedef struct s_textures
{
	char		*no_texture;
	char		*so_texture;
	char		*we_texture;
	char		*ea_texture;
	t_tex_img	no_img;
	t_tex_img	so_img;
	t_tex_img	we_img;
	t_tex_img	ea_img;
	int			f_color;
	int			c_color;
	int			duplicates;
}				t_textures;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bits_pp;
	int			line_len;
	int			endian;
	int			win_w;
	int			win_h;
	float		px;
	float		py;
	float		pdx;
	float		pdy;
	float		p_ang;
	char		*map_str;
	char		**map;
	int			map_w;
	int			map_h;
	int			rows;
	int			row_len;
	t_textures	textures;
	t_ray		rays[WIN_W];
	float		z_buffer[WIN_W];
	int			w;
	int			a;
	int			s;
	int			d;
	int			left;
	int			right;
	int			up;
	int			down;
	int			mouse_x_prev;
	int			mouse_active;
	t_enemy	enemies[ENEMY_COUNT];
	int			enemy_count;	t_tex_img	possum_tex;}				t_data;

/* Raycaster utils */
float			deg_to_rad(float a);
float			fix_ang(float a);
int				rgb(float r, float g, float b);
void			put_pixel(t_data *d, int x, int y, int color);

/* Raycaster mini map */
void			draw_line(t_data *d, t_line ln, int color);
void			fill_rect(t_data *d, t_rect rt, int color);
void			draw_map_2d(t_data *d);
void			draw_player_2d(t_data *d);
void			draw_rays_2d(t_data *d);
void		draw_enemy_dots(t_data *d, int map_ox);

/* Raycaster engine */
void			calculate_rays(t_data *d);
void			draw_sky_and_floor(t_data *d);
void			draw_3d_scene(t_data *d);
void			draw_enemies(t_data *d);
void			draw_textured_strip(t_data *d, t_ray *ry, int ray_n, int lh);
void			check_all_lines(t_data *d, t_ray *ry);
void			debug_log(const char *format, ...);
void			load_textures(t_data *d);
void			load_possum_texture(t_data *d);
void			free_textures_img(t_data *d);
int				sample_texture(t_tex_img *tex, float u, float v);

int				handle_keydown(int key, void *param);
int				handle_keyup(int key, void *param);
int				handle_close(void *param);
void			init_player(t_data *d);
void			init_enemies(t_data *d);
int				render_frame(void *param);
void			update_player(t_data *d);
void			init_enemies(t_data *d);
int				render_frame(void *param);
void			update_player(t_data *d);
void			draw_enemy_circle(t_data *d, int cx, int cy);
char			*skip_spaces(char *str);
void			trim_trailing_spaces(char *line);
int				is_rgb(char *str);
int				print_error(char *msg);
char			*get_file_extension(char *path);
int				handle_mouse_move(int x, int y, void *param);
void			recenter_mouse(t_data *d);

void			free_map(t_data *data);
void			parse_textures(char *line, t_textures *textures);
void			free_textures(t_textures *textures);
void			parse_map(t_data *data);
char			*get_next_line(int fd);
void			free_gnl_left(void);
int				parsing(int fd, t_data *data);

/* Parsing validation */
int				data_validation(t_data *data);
int				is_texture_path_valid(char *path);
int				is_file_valid(char *path);
int				is_file_exist(int fd);
int				is_argument_provided(int ac, char **av);
int				is_map(char *line);
int				is_map_valid(char **map, int rows);
int				is_single_player(char **map, int rows);
int				is_map_too_small(char **map, int rows);

#endif
