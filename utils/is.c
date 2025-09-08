/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 14:05:40 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 11:21:17 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	set_direction_and_camera(char c, t_player *player)
{
	if (c == 'N')
	{
		player->dir_y = -1;
		player->plane_x = 0.66;
	}
	else if (c == 'S')
	{
		player->dir_y = 1;
		player->plane_x = -0.66;
	}
	else if (c == 'W')
	{
		player->dir_x = 1;
		player->plane_y = 0.66;
	}
	else if (c == 'E')
	{
		player->dir_x = -1;
		player->plane_y = -0.66;
	}
	player->pos_x += 0.5;
	player->pos_y += 0.5;
}

int	is_good_carac(t_cub3d *cub3d, t_player *player)
{
	int	x;
	int	y;

	y = 0;
	while (cub3d->map[y])
	{
		x = 0;
		while (cub3d->map[y][x])
		{
			if (!caract_for_map(cub3d->map[y][x], cub3d))
				return (free_str(cub3d->map), free_path(cub3d), false);
			if (!verif_0(cub3d->map, cub3d->map[y][x], y, x))
				return (free_str(cub3d->map), free_path(cub3d), false);
			if (is_player(cub3d->map[y][x]))
			{
				player->direction = cub3d->map[y][x];
				player->pos_x = x;
				player->pos_y = y;
				set_direction_and_camera(cub3d->map[y][x], player);
			}
			x++;
		}
		y++;
	}
	return (true);
}

int	in_the_map(char c)
{
	if (c == '0' || c == '1' || is_player(c) || c == '\n')
		return (true);
	return (false);
}

bool	is_space(char c)
{
	if (c == 32 || (c >= 9 && c <= 13))
		return (true);
	return (false);
}

bool	is_player(char c)
{
	if (c == 'N' || c == 'S' || c == 'W' || c == 'E')
		return (true);
	return (false);
}
