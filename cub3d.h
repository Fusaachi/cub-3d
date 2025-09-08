/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 08:53:31 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/18 14:00:43 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# include "libft/libft.h"
# include "mlx/mlx.h"
# include <string.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include "stdbool.h"
# include <X11/keysym.h>
# include "parsing/parsing.h"
# include "minimap/minimap.h"
# include "utils/utils.h"
# include "raycasting/raycasting.h"
# include <math.h>

# define W_WIDTH 1920
# define W_HEIGHT 1080

# define RED 0xFF0000
# define BLACK 0x000000
# define GREY 0x999999

typedef struct s_minimap
{
	void		*character;
	void		*cub;
	void		*floor;
}	t_minimap;

typedef struct s_vec3
{
	char	*name;
	int		nb;
	long	color_nbr;
	long	r;
	long	g;
	long	b;
}t_vec3;

typedef struct s_text
{
	char	*name;
	int		nb;
	char	*path;
	void	*img;
	char	*addr;
	int		width;
	int		height;
	int		bpp;
	int		line_len;
	int		endian;
}t_text;

typedef struct s_player
{
	char		direction;
	float		pos_y;
	float		pos_x;
	float		speed;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;
	double		side_dist_x;
	double		side_dist_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		perp_wall_dist;
	double		wall_x;
	int			tex_x;
	int			tex_y;
	int			line_height;
	int			draw_start;
	int			draw_end;
	int			step_x;
	int			step_y;
	int			map_x;
	int			map_y;
	bool		y_side_is_hit;
	bool		is_hit;
	float		angle;
	bool		key_up;
	bool		key_down;
	bool		key_left;
	bool		key_right;
	bool		key_rright;
	bool		key_rleft;
}t_player;

typedef struct s_cub3d
{
	int		fd;
	int		len;
	char	*line;
	char	*file;
	char	**files;
	char	**texture;
	int		start_map;
	int		end_map;
	int		len_map;
	char	**map;
	int		player;
	int		error;
	t_text	no;
	t_text	so;
	t_text	ea;
	t_text	we;
	t_vec3	ceiling;
	t_vec3	floor;
}	t_cub3d;

typedef struct s_img
{
	void	*mlx;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}t_img;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	t_cub3d		cub3d;
	t_minimap	mini;
	t_player	player;
	t_img		img;
}	t_data;

int		init_data(t_data *data, t_cub3d *cub3d, t_player *player);
int		mousehook(t_data *data);
int		key_press(int keycode, t_data *data);
int		key_release(int keycode, t_data *data);

#endif