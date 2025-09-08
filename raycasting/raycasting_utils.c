/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmurie <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:37:28 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/18 15:37:30 by zmurie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

bool	is_valid_map_pos(t_data *d, int x, int y)
{
	if (y < 0 || y >= d->cub3d.len_map)
		return (false);
	if (x < 0 || !d->cub3d.map[y] || x >= (int)strlen(d->cub3d.map[y]))
		return (false);
	return (true);
}

void	render_ceiling_and_floor(t_img *img, int x, t_player *player, t_data *d)
{
	int	y;

	y = 0;
	while (y < player->draw_start)
		pixel_put(img, x, y++, d->cub3d.ceiling.color_nbr);
	y = player->draw_end;
	while (y < W_HEIGHT)
		pixel_put(img, x, y++, d->cub3d.floor.color_nbr);
}

void	render_window(t_img *img, int color, int x, t_player *player)
{
	int	y;

	y = player->draw_start;
	while (y < player->draw_end)
		pixel_put(img, x, y++, color);
}

void	lowest_and_highest_pixel_in_the_stripe(t_player *player)
{
	if (player->perp_wall_dist != 0)
		player->line_height = (int)(W_HEIGHT / player->perp_wall_dist);
	else
		player->line_height = W_HEIGHT;
	player->draw_start = -player->line_height / 2 + W_HEIGHT / 2;
	if (player->draw_start < 0)
		player->draw_start = 0;
	player->draw_end = player->line_height / 2 + W_HEIGHT / 2;
	if (player->draw_end >= W_HEIGHT || player->draw_end < 0)
		player->draw_end = W_HEIGHT - 1;
}
