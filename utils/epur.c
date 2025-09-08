/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   epur.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 10:10:28 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/02 15:16:06 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

int	epur_len(char *str)
{
	int	i;
	int	len;
	int	end;

	i = skip_space(str);
	end = skip_end(str);
	len = 0;
	while (i <= end && str[i])
	{
		if (i <= end && is_space(str[i]))
		{
			len++;
			while (is_space(str[i]))
				i++;
		}
		if (i <= end && !is_space(str[i]))
			len++;
		i++;
	}
	return (len);
}

char	*epur_strcpy( char *src, char *dest, int len)
{
	int	i;
	int	end;
	int	j;

	i = skip_space (src);
	end = skip_end(src);
	j = -1;
	dest = malloc(sizeof(char *) * len + 1);
	if (!dest)
		exit(EXIT_FAILURE);
	while (i <= end)
	{
		if (ft_isascii(src[i]))
			dest[++j] = src[i];
		while (is_space(src[i]) && is_space(src[i + 1]))
			i++;
		i++;
	}
	dest[++j] = '\0';
	return (dest);
}

char	*epur(char *str)
{
	int		len;
	char	*new_str;

	new_str = NULL;
	len = epur_len(str);
	new_str = epur_strcpy(str, new_str, len);
	free(str);
	return (new_str);
}

int	skip_space(char *str)
{
	int	i;

	i = 0;
	while (str[i] && is_space(str[i]))
		i++;
	return (i);
}

int	skip_end(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	while (is_space(str[i]))
		i--;
	return (i);
}
