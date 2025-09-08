/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 15:20:23 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:54:12 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	verif_map(t_cub3d *cub3d, t_player *player)
{
	if (init_map(cub3d) || !is_good_carac(cub3d, player))
		return (false);
	if (cub3d->player > 1)
	{
		free_str(cub3d->map);
		free(cub3d->we.path);
		free(cub3d->no.path);
		free(cub3d->so.path);
		free(cub3d->ea.path);
		return (fd_printf("Error\nToo much player\n"), false);
	}
	else if (cub3d->player < 1)
	{
		free_str(cub3d->map);
		free(cub3d->we.path);
		free(cub3d->no.path);
		free(cub3d->so.path);
		free(cub3d->ea.path);
		return (fd_printf("Error\nNo enough player\n"), false);
	}
	return (true);
}

static int	start_map(char **str)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		j = 0;
		while (str[i][j] == ' ')
			j++;
		if (str[i][j] == '\n' || is_player(str[i][j]) || str[i][j] == 'C'
			|| str[i][j] == 'F')
			i++;
		else
			break ;
	}
	return (i);
}

int	len_map(char **str, t_cub3d *cub3d)
{
	int	i;

	cub3d->start_map = start_map(str);
	i = cub3d->start_map;
	while (str[i])
	{
		cub3d->len_map++;
		i++;
	}
	i--;
	while (i > cub3d->start_map)
	{
		while (str[i][0] == '\n')
		{
			i--;
			cub3d->len_map--;
		}
		break ;
	}
	cub3d->end_map = i;
	return (cub3d->len_map);
}

int	caract_for_map(char c, t_cub3d *cub3d)
{
	if (in_the_map(c) || c == ' ')
	{
		if (is_player(c))
			cub3d->player++;
		return (true);
	}
	return (fd_printf("Error\nIsn't good caractere\n"), false);
}

int	verif_0(char **map, char c, int i, int j)
{
	if (c == '0' || is_player(c))
	{
		if (j - 1 < 0 || i - 1 < 0)
			return (fd_printf("Error\nMap no valid\n"), false);
		if (map[0] == NULL || map[i + 1] == NULL || is_player(map[i][0]))
			return (fd_printf("Error\nMap no valid\n"), false);
		if (!in_the_map(map[i][j - 1]) || !in_the_map(map[i][j + 1])
			|| !in_the_map(map[i - 1][j]) || !in_the_map(map[i + 1][j]))
			return (fd_printf("Error\nMap no valid\n"), false);
	}
	return (true);
}
