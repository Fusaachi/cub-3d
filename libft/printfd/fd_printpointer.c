/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_printpointer.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 11:23:13 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 14:51:18 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_putnubbase(int fd, unsigned long adresse, char *base)
{
	int	count;

	count = 0;
	if (adresse >= 16)
		count = fd_putnubbase(fd, (adresse / 16), base);
	fd_putchar(fd, base[(adresse % 16)]);
	return (count + 1);
}

int	fd_printpointer(int fd, void *adresse)
{
	int	count;

	count = 0;
	if (adresse == NULL)
		return (fd_putstr(fd, "(nil)"));
	count += fd_putstr(fd, "0x");
	count += fd_putnubbase(fd, (unsigned long)adresse, "0123456789abcdef");
	return (count);
}
