/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_assign.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 11:01:02 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:55:36 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	textures_assign(char **s, t_cub3d *cub, int i, int len)
{
	if (s == NULL)
		exit(1);
	if (s[1] != NULL)
		len = ft_strlen(s[1]);
	if (len < 4)
		return (free_str(s), inc_err(cub, "Error\nnot good format\n"), 1);
	while (s[i])
		i++;
	if (!ft_strncmp(s[0], "SO", 2) && i == 2)
		cub->so.path = cp_assign(s[1], &cub->so, cub);
	else if (!ft_strncmp(s[0], "NO", 2) && i == 2)
		cub->no.path = cp_assign(s[1], &cub->no, cub);
	else if (!ft_strncmp(s[0], "EA", 2) && i == 2)
		cub->ea.path = cp_assign(s[1], &cub->ea, cub);
	else if (!ft_strncmp(s[0], "WE", 2) && i == 2)
		cub->we.path = cp_assign(s[1], &cub->we, cub);
	else if (!ft_strncmp(s[0], "F", 1) && i == 2)
		ceiling_floor_assign(splitcolor(s[1], ',', 0, 0), cub, &cub->floor);
	else if (!ft_strncmp(s[0], "C", 1) && i == 2)
		ceiling_floor_assign(splitcolor(s[1], ',', 0, 0), cub, &cub->ceiling);
	else
		return (free_str(s), inc_err(cub, "Error\nWrong textures\n"), 1);
	free_str(s);
	return (0);
}

char	*cp_assign(char *str, t_text *text, t_cub3d *cub3d)
{
	int	len;

	len = ft_strlen(str);
	if (text->nb == 0)
	{
		if (ft_strncmp(&str[len - 4], ".xpm", 4) && cub3d->error == 0)
		{
			cub3d->error++;
			fd_printf("Error\nthis is not a file .xpm for %s\n", text->name);
		}
		text->path = ft_strdup(str);
		if (text->path == NULL)
			return (NULL);
	}
	text->nb += 1;
	if (text->nb > 1 && cub3d->error == 0)
	{
		cub3d->error++;
		fd_printf("Error\nToo many %s textures\n", text->name);
	}
	return (text->path);
}

static long	get_color_nbr(t_vec3 *vec)
{
	return ((vec->r << 16) | (vec->g << 8) | vec->b);
}

int	ceiling_floor_assign(char **color, t_cub3d *cub3d, t_vec3 *vec)
{
	int	i;
	int	j;

	if (color == NULL)
		(free_path(cub3d), free_str(cub3d->files), exit (1));
	vec->nb++;
	if (vec->nb != 1 && cub3d->error == 0)
	{
		cub3d->error++;
		fd_printf("Error\nToo much %s textures\n", vec->name);
	}
	i = 0;
	j = 0;
	while (color[i])
		i++;
	if (i != 3 || color[2][0] == '\0')
		return (free_str(color), inc_err(cub3d, "Error\nWrong format rgb\n"), 1);
	if (verif_err(color, cub3d, i, j))
		return (free_str(color), 1);
	vec->r = ft_atol(color[0]);
	vec->g = ft_atol(color[1]);
	vec->b = ft_atol(color[2]);
	vec->color_nbr = get_color_nbr(vec);
	free_str(color);
	return (0);
}

void	inc_err(t_cub3d *cub3d, char *str)
{
	if (cub3d->error == 0)
	{
		cub3d->error++;
		fd_printf("%s\n", str);
	}
}
