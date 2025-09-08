/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 14:20:17 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:48:34 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	free_str(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

void	free_path(t_cub3d *cub3d)
{
	if (cub3d->ea.path != NULL)
		free(cub3d->ea.path);
	if (cub3d->so.path != NULL)
		free(cub3d->so.path);
	if (cub3d->no.path != NULL)
		free(cub3d->no.path);
	if (cub3d->we.path != NULL)
		free(cub3d->we.path);
}

void	free_textures(t_data *data, t_cub3d *cub3d)
{
	if (cub3d->ea.img != NULL)
		mlx_destroy_image(data->mlx, cub3d->ea.img);
	if (cub3d->so.img != NULL)
		mlx_destroy_image(data->mlx, cub3d->so.img);
	if (cub3d->no.img != NULL)
		mlx_destroy_image(data->mlx, cub3d->no.img);
	if (cub3d->we.img != NULL)
		mlx_destroy_image(data->mlx, cub3d->we.img);
}

void	exit_game(t_data *data)
{
	mlx_loop_end(data->mlx);
	free_textures(data, &data->cub3d);
	if (data->mlx && data->img.mlx)
		mlx_destroy_image(data->mlx, data->img.mlx);
	if (data->mlx && data->win)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
		mlx_destroy_display(data->mlx);
	free(data->mlx);
	free_str(data->cub3d.map);
	exit(0);
}
