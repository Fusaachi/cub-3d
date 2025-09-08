/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbrbase.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 17:56:45 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 14:53:30 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_putnbrbase(int fd, unsigned int integer, char *base)
{
	long	temp;
	int		count;

	count = 0;
	temp = integer;
	if (integer < 0)
	{
		temp *= -1;
		fd_putchar(fd, '-');
		count++;
	}
	if (temp >= (int)ft_strlen(base))
		count = fd_putnbrbase(fd, temp / ft_strlen(base), base);
	fd_putchar(fd, base[(temp % ft_strlen(base))]);
	return (count + 1);
}
