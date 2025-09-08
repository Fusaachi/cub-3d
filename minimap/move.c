/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 16:24:16 by zmurie            #+#    #+#             */
/*   Updated: 2025/07/24 11:24:48 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap.h"

void	move_player(t_data *data, t_player *player)
{
	float	speed;
	float	rotate;

	speed = 0.08;
	rotate = 0.03;
	move_up_down(data, player, speed);
	move_left_right(data, player, speed);
	move_rotate(player, rotate);
}

void	move_up_down(t_data *data, t_player *player, float speed)
{
	if (player->key_up)
	{
		if (data->cub3d.map[(int)(player->pos_y + ((player->dir_y * speed)))]
			[(int)(player->pos_x)] != '1')
			player->pos_y += speed * player->dir_y;
		if (data->cub3d.map[(int)(player->pos_y)]
			[(int)(player->pos_x + (player->dir_x * speed))] != '1')
			player->pos_x += speed * player->dir_x;
	}
	if (player->key_down)
	{
		if (data->cub3d.map[(int)(player->pos_y - (player->dir_y * speed))]
			[(int)player->pos_x] != '1')
			player->pos_y -= (speed * player->dir_y);
		if (data->cub3d.map[(int)(player->pos_y)]
			[(int)(player->pos_x - (player->dir_x * speed))] != '1')
			player->pos_x -= speed * player->dir_x;
	}
}

void	move_left_right(t_data *data, t_player *player, float speed)
{
	if (player->key_left)
	{
		if (data->cub3d.map[(int)player->pos_y]
			[(int)(player->pos_x + (player->dir_y * speed))] != '1')
			player->pos_x += speed * player->dir_y;
		if (data->cub3d.map[(int)(player->pos_y - (player->dir_x * speed))]
			[(int)player->pos_x] != '1')
				player->pos_y -= speed * player->dir_x;
	}
	if (player->key_right)
	{
		if (data->cub3d.map[(int)player->pos_y]
			[(int)(player->pos_x - (player->dir_y * speed))] != '1')
			player->pos_x -= speed * player->dir_y;
		if (data->cub3d.map[(int)(player->pos_y + (player->dir_x * speed))]
			[(int)player->pos_x] != '1')
			player->pos_y += speed * player->dir_x;
	}
}

void	move_rotate(t_player *p, float rotate)
{
	double	old_dir_x;
	double	oldplane_x;

	if (p->key_rright)
	{
		old_dir_x = p->dir_x;
		p->dir_x = p->dir_x * cos(rotate) - p->dir_y * sin(rotate);
		p->dir_y = old_dir_x * sin(rotate) + p->dir_y * cos(rotate);
		oldplane_x = p->plane_x;
		p->plane_x = p->plane_x * cos(rotate) - p->plane_y * sin(rotate);
		p->plane_y = oldplane_x * sin(rotate) + p->plane_y * cos(rotate);
	}
	if (p->key_rleft)
	{
		old_dir_x = p->dir_x;
		p->dir_x = p->dir_x * cos(-rotate) - p->dir_y * sin(-rotate);
		p->dir_y = old_dir_x * sin(-rotate) + p->dir_y * cos(-rotate);
		oldplane_x = p->plane_x;
		p->plane_x = p->plane_x * cos(-rotate) - p->plane_y * sin(-rotate);
		p->plane_y = oldplane_x * sin(-rotate) + p->plane_y * cos(-rotate);
	}
}
