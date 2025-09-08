/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 17:56:45 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 14:52:26 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_putnbr(int fd, int integer)
{
	long	temp;
	char	c;

	temp = integer;
	if (temp == 0)
		return (fd_putchar(fd, '0'));
	if (integer < 0)
	{
		temp *= -1;
		fd_putchar(fd, '-');
	}
	if (temp >= 10)
		fd_putnbr(fd, temp / 10);
	c = (temp % 10) + 48;
	fd_putchar(fd, c);
	return (ft_countnb_long(integer));
}
