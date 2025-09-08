/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 15:21:43 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/23 16:55:08 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	init_player(t_player *player)
{
	player->key_down = false;
	player->key_left = false;
	player->key_right = false;
	player->key_up = false;
	player->key_rleft = false;
	player->key_rright = false;
	player->pos_x = 0;
	player->pos_y = 0;
	player->dir_x = 0;
	player->dir_y = 0;
	player->plane_x = 0;
	player->plane_y = 0;
	player->camera_x = 0;
	init_player2(player);
}

void	init_player2(t_player *player)
{
	player->ray_dir_x = 0;
	player->ray_dir_y = 0;
	player->side_dist_x = 0;
	player->side_dist_y = 0;
	player->delta_dist_x = 0;
	player->delta_dist_y = 0;
	player->perp_wall_dist = 0;
	player->line_height = 0;
	player->draw_start = 0;
	player->draw_end = 0;
	player->is_hit = false;
	player->y_side_is_hit = false;
	player->tex_x = 0;
	player->tex_y = 0;
	player->wall_x = 0;
}

static void	init_texture(char *path, t_data *d, t_text *text)
{	
	text->img = mlx_xpm_file_to_image(d->mlx, path,
			&text->width, &text->height);
	if (text->img == NULL)
	{
		text->addr = NULL;
		return ;
	}
	text->addr = mlx_get_data_addr(text->img, &text->bpp,
			&text->line_len, &text->endian);
}

int	init_images(t_data *data, t_cub3d *cub3d)
{
	init_texture(data->cub3d.no.path, data, &data->cub3d.no);
	init_texture(data->cub3d.so.path, data, &data->cub3d.so);
	init_texture(data->cub3d.we.path, data, &data->cub3d.we);
	init_texture(data->cub3d.ea.path, data, &data->cub3d.ea);
	free_path(cub3d);
	if (cub3d->ea.img == NULL || cub3d->so.img == NULL
		|| cub3d->no.img == NULL || cub3d->we.img == NULL)
	{
		fd_printf("Error\nFile doesn't exist or empty\n");
		return (free_str(cub3d->map), free_textures(data, cub3d), 1);
	}
	return (0);
}
