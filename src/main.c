/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 14:36:17 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:48:10 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	main(int argc, char **argv)
{
	t_data		data;
	t_cub3d		cub3d;
	t_player	player;

	init_player(&player);
	if (verif_arg(argc, argv, &cub3d) || verif_files(&cub3d)
		|| !verif_map(&cub3d, &player))
		return (1);
	init_data(&data, &cub3d, &player);
	(void)data;
	return (0);
}

int	init_data(t_data *data, t_cub3d *cub3d, t_player *player)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (1);
	data->cub3d = *cub3d;
	data->player = *player;
	if (init_images(data, &data->cub3d))
		return (mlx_destroy_display(data->mlx), free(data->mlx), 1);
	data->win = mlx_new_window(data->mlx, W_WIDTH, W_HEIGHT, "cub3D");
	if (!data->win)
		return (free(data->win), 1);
	if (!data->cub3d.no.img || !data->cub3d.so.img
		|| !data->cub3d.we.img || !data->cub3d.ea.img)
		return (fd_printf("Error: Failed to load one or more textures\n"), 1);
	data->img.mlx = mlx_new_image(data->mlx, W_WIDTH, W_HEIGHT);
	if (data->img.mlx == NULL)
		(exit_game(data), exit(1));
	data->img.addr = mlx_get_data_addr(data->img.mlx, &data->img.bpp,
			&data->img.line_len, &data->img.endian);
	mlx_hook(data->win, 17, 0, &mousehook, data);
	mlx_hook(data->win, 2, 1L << 0, &key_press, data);
	mlx_hook(data->win, 3, 1L << 1, &key_release, data);
	mlx_loop_hook(data->mlx, &render, data);
	mlx_loop(data->mlx);
	return (0);
}
