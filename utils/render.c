/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 15:17:02 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/18 17:39:56 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

int	render(t_data *data)
{
	if (data->win == NULL)
		return (1);
	move_player(data, &data->player);
	raycasting(data, &data->player);
	put_minimap(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img.mlx, 0, 0);
	return (0);
}
