/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:32:39 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/16 15:20:15 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

int	mousehook(t_data *data)
{
	exit_game(data);
	return (0);
}

int	key_press(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		exit_game(data);
	else if (keycode == XK_w || keycode == XK_W)
		data->player.key_up = true;
	else if (keycode == XK_a || keycode == XK_A)
		data->player.key_left = true;
	else if (keycode == XK_s || keycode == XK_S)
		data->player.key_down = true;
	else if (keycode == XK_d || keycode == XK_D)
		data->player.key_right = true;
	else if (keycode == XK_Right)
		data->player.key_rright = true;
	else if (keycode == XK_Left)
		data->player.key_rleft = true;
	return (0);
}

int	key_release(int keycode, t_data *data)
{
	if (keycode == XK_w || keycode == XK_W)
		data->player.key_up = false;
	else if (keycode == XK_a || keycode == XK_A)
		data->player.key_left = false;
	else if (keycode == XK_s || keycode == XK_S)
		data->player.key_down = false;
	else if (keycode == XK_d || keycode == XK_D)
		data->player.key_right = false;
	else if (keycode == XK_Right)
		data->player.key_rright = false;
	else if (keycode == XK_Left)
		data->player.key_rleft = false;
	return (0);
}
