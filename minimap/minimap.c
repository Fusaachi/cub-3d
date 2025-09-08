/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 13:56:47 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 11:30:43 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap.h"

static size_t	ft_tablen(char **tab)
{
	size_t	i;

	i = 0;
	while (tab[i])
		i++;
	return (i);
}

void	put_player(t_data *data, int len_x, int len_y, int color)
{
	int	y;
	int	x;

	y = -4;
	while (++y < 3)
	{
		x = -4;
		while (++x < 3)
			pixel_put(&data->img, (len_x) / 2 + x, (len_y) / 2 + y, color);
	}
}

static int	check_wall_map(t_player *player, char **map, int width, int height)
{
	float	x_pl;
	float	y_pl;
	float	pos_x;
	float	pos_y;

	x_pl = player->pos_x;
	y_pl = player->pos_y;
	if (width < (WIDTH_MAP / 2.0))
		pos_x = x_pl - (((WIDTH_MAP / 2.0) - width) / PIXEL_BY_CASE);
	else
		pos_x = x_pl + ((width - (WIDTH_MAP / 2.0)) / PIXEL_BY_CASE);
	if (height < (HEIGHT_MAP / 2.0))
		pos_y = y_pl - (((HEIGHT_MAP / 2.0) - height) / PIXEL_BY_CASE);
	else
		pos_y = y_pl + ((height - (HEIGHT_MAP / 2.0)) / PIXEL_BY_CASE);
	if ((size_t)pos_y >= ft_tablen(map)
		|| (size_t)pos_x >= ft_strlen(map[(int)pos_y]))
		return (-1);
	if (!map[(int)pos_y][(int)pos_x] || map[(int)pos_y][(int)pos_x] == '\n')
		return (-1);
	if (pos_y < 0 || pos_x < 0 || map[(int)pos_y][(int)pos_x] == ' '
			|| map[(int)pos_y][(int)pos_x] == '1')
		return (false);
	return (true);
}

void	put_minimap(t_data *data)
{
	int	x;
	int	y;

	y = -1;
	while (++y < HEIGHT_MAP)
	{
		x = -1;
		while (++x < WIDTH_MAP)
		{
			if ((x + y) % 2 == 1)
			{
				if (check_wall_map(&data->player,
						data->cub3d.map, x, y) == 1)
					pixel_put(&data->img, x + 20, y + 20, BLACK);
				else
					pixel_put(&data->img, x + 20, y + 20, GREY);
			}		
		}
	}
	put_player(data, WIDTH_MAP + 40, HEIGHT_MAP + 40, RED);
}
