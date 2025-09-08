/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_2d.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 10:59:26 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/24 11:24:39 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static void	length_of_ray(t_player *player, int i)
{
	player->camera_x = 2 * i / (double)W_WIDTH - 1;
	player->ray_dir_x = player->dir_x + player->plane_x * player->camera_x;
	player->ray_dir_y = player->dir_y + player->plane_y * player->camera_x;
	if (player->ray_dir_x == 0)
		player->delta_dist_x = pow(10, 30);
	else
		player->delta_dist_x = fabs(1 / player->ray_dir_x);
	if (player->ray_dir_y == 0)
		player->delta_dist_y = pow(10, 30);
	else
		player->delta_dist_y = fabs(1 / player->ray_dir_y);
}

static void	step_and_initial_dist_y(t_player *player)
{
	if (player->ray_dir_y < 0)
	{
		player->step_y = -1;
		player->side_dist_y = (player->pos_y - player->map_y)
			* player->delta_dist_y;
	}
	else
	{
		player->step_y = 1;
		player->side_dist_y = (player->map_y + 1 - player->pos_y)
			* player->delta_dist_y;
	}
}

static void	step_and_initial_dist(t_player *player)
{
	player->map_x = (int)player->pos_x;
	player->map_y = (int)player->pos_y;
	if (player->ray_dir_x < 0)
	{
		player->step_x = -1;
		player->side_dist_x = (player->pos_x - player->map_x)
			* player->delta_dist_x;
	}
	else
	{
		player->step_x = 1;
		player->side_dist_x = (player->map_x + 1 - player->pos_x)
			* player->delta_dist_x;
	}
	step_and_initial_dist_y(player);
}

static void	digital_differential_analysis(t_data *d, t_player *player)
{
	player->is_hit = false;
	while (player->is_hit == false)
	{
		if (player->side_dist_x < player->side_dist_y)
		{
			player->side_dist_x += player->delta_dist_x;
			player->map_x += player->step_x;
			player->y_side_is_hit = 0;
		}
		else
		{
			player->side_dist_y += player->delta_dist_y;
			player->map_y += player->step_y;
			player->y_side_is_hit = 1;
		}
		if (!is_valid_map_pos(d, player->map_x, player->map_y))
		{
			player->is_hit = true;
		}
		else if (d->cub3d.map[player->map_y][player->map_x] == '1')
		{
			player->is_hit = true;
		}
	}
}

void	raycasting(t_data *d, t_player *player)
{
	int	i;

	i = 0;
	while (i < W_WIDTH)
	{
		length_of_ray(player, i);
		step_and_initial_dist(player);
		digital_differential_analysis(d, player);
		if (player->y_side_is_hit == 0)
			player->perp_wall_dist = (player->side_dist_x
					- player->delta_dist_x);
		else
			player->perp_wall_dist = (player->side_dist_y
					- player->delta_dist_y);
		lowest_and_highest_pixel_in_the_stripe(player);
		if (!is_valid_map_pos(d, player->map_x, player->map_y)
			|| d->cub3d.map[player->map_y][player->map_x] == '1')
		{
			render_ceiling_and_floor(&d->img, i, player, d);
			render_textured_wall(d, i, player);
		}
		i++;
	}
}
