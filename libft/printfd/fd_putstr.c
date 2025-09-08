/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 17:56:45 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 14:54:24 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_putstr(int fd, char *str)
{
	int	i;
	int	count;

	i = 0;
	if (str == NULL)
		return (fd_putstr(fd, "(null)"));
	while (str[i] != '\0')
	{
		count = fd_putchar(fd, str[i]);
		i++;
	}
	return (i);
}
