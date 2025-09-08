/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_printunsigned.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 11:07:19 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 14:49:30 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_printunsigned(int fd, unsigned int integer)
{
	unsigned int	temp;
	char			c;

	temp = integer;
	if (temp >= 10)
		fd_printunsigned(fd, temp / 10);
	c = (temp % 10) + 48;
	fd_putchar(fd, c);
	return (ft_countnb_long(temp));
}
