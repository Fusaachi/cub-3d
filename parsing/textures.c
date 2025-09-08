/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 13:22:24 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 17:36:49 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	verif_len_textures(t_cub3d *cub3d, int i, int j, int len)
{
	while (cub3d->files[i])
	{
		j = 0;
		while (cub3d->files[i] && cub3d->files[i][0] == '\n')
			i++;
		while (cub3d->files[i] && cub3d->files[i][j] == ' ')
			j++;
		if (cub3d->files[i] && ft_isalpha(cub3d->files[i][j]))
			len ++;
		else if (!cub3d->files[i])
			return (free_str(cub3d->files), fd_printf("Error\nNo Map\n"), 1);
		else if ((cub3d->files[i] && ft_isdigit(cub3d->files[i][j])))
			break ;
		i++;
	}
	if (!cub3d->files[i])
		return (free_str(cub3d->files), fd_printf("Error\nNo Map\n"), 1);
	cub3d->len = i;
	if (len > 6)
		return (fd_printf("Error\nToo much textures\n"),
			free_str(cub3d->files), 1);
	else if (len < 6)
		return (fd_printf("Error\nNot enought textures\n"),
			free_str(cub3d->files), 1);
	return (0);
}

int	verif_textures(t_cub3d *cub3d, int i, int j)
{
	init_alltext(cub3d);
	while (i < cub3d->len)
	{
		j = 0;
		while (cub3d->files[i][0] == '\n' && i < cub3d->len)
			i++;
		while (cub3d->files[i] && cub3d->files[i][j] == ' ' && i < cub3d->len)
			j++;
		if (i < cub3d->len && ft_isalpha(cub3d->files[i][j]))
		{
			cub3d->files[i] = epur(cub3d->files[i]);
			if (textures_assign(ft_split(cub3d->files[i], ' '), cub3d, 0, 0))
				return (free_str(cub3d->files), 1);
		}
		i++;
	}
	verif_key(cub3d);
	if (cub3d->error != 0)
		return (free_str(cub3d->files), 1);
	return (0);
}

int	verif_err(char **color, t_cub3d *cub3d, int i, int j)
{
	i = 0;
	while (color[i])
	{
		j = 0;
		if (ft_strlen(color[i]) > 3)
			return (inc_err(cub3d, "Error\nWrong format rgb\n"), 1);
		while (color[i][j])
		{
			if ((color[i][j] >= '0' && color[i][j] <= '9')
				|| color[i][j] == '-')
				j++;
			else
				return (inc_err(cub3d, "Error\nIsn't a number\n"), 1);
		}
		i++;
	}
	return (0);
}

void	verif_key(t_cub3d *cub)
{
	if (cub->ea.nb != 1 || cub->no.nb != 1 || cub->we.nb != 1 || cub->so.nb != 1
		|| cub->ceiling.nb != 1 || cub->floor.nb != 1)
		cub->error++;
	if (cub->ceiling.r < 0 || cub->ceiling.r > 255 || cub->ceiling.g < 0
		|| cub->ceiling.g > 255 || cub->ceiling.b < 0 || cub->ceiling.b > 255)
	{
		if (cub->error == 0)
			fd_printf("Error\nCeiling doesn't have a rgb between [0,255]\n");
		cub->error++;
	}
	if (cub->floor.r < 0 || cub->floor.r > 255 || cub->floor.g < 0
		|| cub->floor.g > 255 || cub->floor.b < 0 || cub->floor.b > 255)
	{
		if (cub->error == 0)
			fd_printf("Error\nFloor doesn't have a rgb between [0,255]\n");
		cub->error++;
	}	
}

int	verif_dup_texture(t_cub3d *cub3d)
{
	char	*ea;
	char	*so;
	char	*no;
	char	*we;
	int		i;

	ea = cub3d->ea.path;
	so = cub3d->so.path;
	no = cub3d->no.path;
	we = cub3d->we.path;
	i = ft_strlen(ea);
	if (ft_strncmp(ea, so, i) == 0 || ft_strncmp(ea, no, i) == 0
		|| ft_strncmp(ea, we, i) == 0
		|| ft_strncmp(so, no, ft_strlen(so)) == 0
		|| ft_strncmp(so, we, ft_strlen(so)) == 0
		|| ft_strncmp(no, we, ft_strlen(no)) == 0)
		return (free_str(cub3d->files),
			fd_printf("Error\nTwo textures have the same file\n"), 1);
	return (0);
}
