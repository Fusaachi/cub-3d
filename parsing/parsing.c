/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 09:48:29 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 14:54:24 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	verif_arg(int argc, char **argv, t_cub3d *cub3d)
{
	if (argc != 2)
		return (fd_printf("Error\nBad arguments\n"), 1);
	if (verif_namefile(argv[1]))
		return (fd_printf("Error\nNot good file\n"), 1);
	cub3d->fd = open(argv[1], O_RDONLY);
	if (cub3d->fd == -1)
		return (fd_printf("Error\nFile doesn't exist\n"), 1);
	return (0);
}

int	verif_namefile(char *str)
{
	int	len;

	len = ft_strlen(str);
	if (ft_strlen(str) <= 4 || ft_strncmp(&str[len - 4], ".cub", 4))
		return (1);
	return (0);
}

int	verif_files(t_cub3d *cub3d)
{
	cub3d->line = get_next_line(cub3d->fd);
	if (cub3d->line == NULL)
		return (fd_printf("Error\nThe file is empty\n"), 1);
	init_cub3d(cub3d);
	while (cub3d->line != NULL)
	{
		cub3d->file = ft_strjoin_gnl(cub3d->file, cub3d->line);
		if (!cub3d->file)
			return (free(cub3d->line), 1);
		free(cub3d->line);
		cub3d->line = get_next_line(cub3d->fd);
	}
	cub3d->files = splitfiles(cub3d->file, '\n', 0, 0);
	if (cub3d->files == NULL)
		return (free(cub3d->file), 1);
	free(cub3d->file);
	if (verif_len_textures(cub3d, 0, 0, 0))
		return (1);
	if (verif_textures(cub3d, 0, 0) || verif_dup_texture(cub3d))
		return (free_path(cub3d), 1);
	return (0);
}

char	*ft_init(char *cp)
{
	char	*str;
	int		i;

	i = 0;
	while (cp[i] && cp[i] != '\n')
		i++;
	str = malloc(sizeof(char) * (i + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (cp[i] != '\0' && cp[i] != '\n')
	{
		str[i] = cp[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
