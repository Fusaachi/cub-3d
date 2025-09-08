/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 10:48:44 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:50:33 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	init_cub3d(t_cub3d *cub3d)
{
	cub3d->file = ft_init("");
	if (cub3d->file == NULL)
		(free(cub3d->line), exit(1));
	cub3d->error = 0;
	cub3d->player = 0;
	cub3d->end_map = 0;
	cub3d->start_map = 0;
	cub3d->len_map = 0;
}

void	init_alltext(t_cub3d *cub3d)
{
	init_text(&cub3d->so, "south");
	init_text(&cub3d->no, "north");
	init_text(&cub3d->we, "west");
	init_text(&cub3d->ea, "east");
	init_color(&cub3d->ceiling, "ceiling");
	init_color(&cub3d->floor, "floor");
}

void	init_text(t_text *txt, char *name)
{
	txt->name = name;
	txt->nb = 0;
	txt->path = NULL;
}

void	init_color(t_vec3 *vec, char *name)
{
	vec->name = name;
	vec->nb = 0;
	vec->color_nbr = 0;
	vec->r = 0;
	vec->g = 0;
	vec->b = 0;
}

int	init_map(t_cub3d *cub3d)
{
	int	i;
	int	j;

	j = len_map(cub3d->files, cub3d);
	i = cub3d->start_map;
	cub3d->map = malloc(sizeof(char *) * (j + 1));
	if (!cub3d->map)
		return (free_path(cub3d), free_str(cub3d->files), 1);
	j = 0;
	while (i <= cub3d->end_map)
	{
		cub3d->map[j] = ft_strdup(cub3d->files[i]);
		if (cub3d->map[j] == NULL)
			(free_path(cub3d), free_str(cub3d->files), exit(1));
		i++;
		j++;
	}
	cub3d->map[j] = NULL;
	free_str(cub3d->files);
	return (0);
}
