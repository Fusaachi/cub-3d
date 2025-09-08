/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 16:48:29 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/04 11:10:16 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	fd_printf(const char *format, ...)
{
	va_list	ap;
	int		i;
	int		count;

	va_start(ap, format);
	i = 0;
	count = 0;
	if (format == NULL)
		return (0);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			count = fd_putparams(format, &i, count, ap);
		}
		else
			count += fd_putchar(2, format[i]);
		i++;
	}
	va_end(ap);
	return (count);
}

int	fd_putparams(const char *format, int *i, int count, va_list ap)
{
	if (format[*i] == 'i' || format[*i] == 'd')
		count += fd_putnbr(2, va_arg(ap, int));
	else if (format[*i] == 'c')
		count += fd_putchar(2, va_arg(ap, int));
	else if (format[*i] == 's')
		count += fd_putstr(2, va_arg(ap, char *));
	else if (format[*i] == 'u')
		count += fd_printunsigned(2, va_arg(ap, unsigned int));
	else if (format[*i] == 'x')
		count += fd_putnbrbase(2, va_arg(ap, int), "0123456789abcdef");
	else if (format[*i] == 'X')
		count += fd_putnbrbase(2, va_arg(ap, int), "0123456789ABCDEF");
	else if (format[*i] == 'p')
		count += fd_printpointer(2, va_arg(ap, void *));
	else if (format[*i] == '%')
		count += fd_putchar(2, '%');
	return (count);
}

// int	main(void)
// {
// 	int	*a;
// 	int b = 5;
// 	a = NULL;
// 	printf("%i\n",ft_printf("%p\n", (void*)0));
// 	printf("%i\n",printf("%p\n",(void*)0 ));
// }
