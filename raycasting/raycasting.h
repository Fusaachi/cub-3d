/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmurie <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 10:58:48 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/10 10:58:49 by zmurie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# include "../cub3d.h"

typedef struct s_img	t_img;
typedef struct s_data	t_data;
typedef struct s_player	t_player;

void	raycasting(t_data *d, t_player *player);
bool	is_valid_map_pos(t_data *d, int x, int y);
int		get_wall_color(t_player *player);
void	render_ceiling_and_floor(t_img *img, int x, t_player *player,
			t_data *d);
void	render_window(t_img *img, int color, int x, t_player *player);
void	render_textured_wall(t_data *d, int x, t_player *player);
void	lowest_and_highest_pixel_in_the_stripe(t_player *player);

#endif
