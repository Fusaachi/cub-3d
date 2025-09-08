/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 15:38:54 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/22 09:59:48 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIMAP_H
# define MINIMAP_H

# include "../cub3d.h"
# define KEY_ESCAPE 65307
# define KEY_LEFT 97
# define KEY_RIGHT 100
# define KEY_UP 119
# define KEY_DOWN 115

# define HEIGHT_MAP 160
# define WIDTH_MAP 300
# define PIXEL_BY_CASE 15.0

typedef struct s_cub3d		t_cub3d;
typedef struct s_player		t_player;
typedef struct s_data		t_data;
typedef struct s_text		t_text;
typedef struct s_vec3		t_vec3;
typedef struct s_minimap	t_minimap;
typedef enum e_direction	t_direction;

void	move_player(t_data *data, t_player *player);
void	move_up_down(t_data *data, t_player *player, float speed);
void	move_left_right(t_data *data, t_player *player, float speed);
void	move_rotate(t_player *p, float rotate);
void	put_case(t_data *data, int x, int y, int color);
void	put_player(t_data *data, int x, int y, int color);

#endif