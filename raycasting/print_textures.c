/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmurie <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 16:01:08 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/21 16:01:13 by zmurie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static int	get_pixel_color(t_text *img, int x, int y)
{
	char	*pixel;
	int		color;

	pixel = img->addr + (y * img->line_len + x * (img->bpp / 8));
	if (img->bpp == 32)
		color = *(int *)pixel;
	else
		color = *(unsigned int *)pixel & 0x00FFFFFF;
	return (color);
}

static double	calculate_wall_x(t_player *player)
{
	double	wallx;

	if (player->y_side_is_hit == 0)
		wallx = player->pos_y + player->perp_wall_dist * player->ray_dir_y;
	else
		wallx = player->pos_x + player->perp_wall_dist * player->ray_dir_x;
	wallx -= floor(wallx);
	return (wallx);
}

static t_text	get_texture_index(t_data *d, t_player *player)
{
	if (player->y_side_is_hit == 0)
	{
		if (player->ray_dir_x > 0)
			return (d->cub3d.ea);
		else
			return (d->cub3d.we);
	}
	else
	{
		if (player->ray_dir_y > 0)
			return (d->cub3d.no);
		else
			return (d->cub3d.so);
	}
}

void	render_textured_wall(t_data *d, int x, t_player *player)
{
	t_text	tex_dir;
	double	step;
	double	tex_pos;
	int		y;
	int		color;

	tex_dir = get_texture_index(d, player);
	player->wall_x = calculate_wall_x(player);
	player->tex_x = (int)(player->wall_x * (double)tex_dir.width);
	if (player->y_side_is_hit == 0 && player->ray_dir_x > 0)
		player->tex_x = tex_dir.width - player->tex_x - 1;
	if (player->y_side_is_hit == 1 && player->ray_dir_y < 0)
		player->tex_x = tex_dir.width - player->tex_x - 1;
	step = 1.0 * tex_dir.height / player->line_height;
	tex_pos = (player->draw_start - W_HEIGHT / 2
			+ player->line_height / 2) * step;
	y = player->draw_start;
	while (y < player->draw_end)
	{
		player->tex_y = (int)tex_pos & (tex_dir.height - 1);
		tex_pos += step;
		color = get_pixel_color(&tex_dir, player->tex_x, player->tex_y);
		pixel_put(&d->img, x, y++, color);
	}
}
