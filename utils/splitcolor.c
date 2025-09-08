/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   splitcolor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiroux <pgiroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 10:37:46 by pgiroux           #+#    #+#             */
/*   Updated: 2025/07/24 13:43:56 by pgiroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static size_t	countword(char const *s, char c)
{
	size_t	i;
	size_t	nbword;

	i = 0;
	nbword = 0;
	while (s[i] && (s[i] == '\n' || s[i] == c))
		i++;
	while (s[i] != '\0')
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
			nbword++;
		else if (s[i] == c && (s[i - 1] == c || s[i + 1] == '\0'))
			nbword++;
		i++;
	}
	return (nbword);
}

static int	incre_i(char const *s, size_t i, char c)
{
	while (s[i] != c && s[i] != '\0')
		i++;
	return (i);
}

static char	**init_counter(size_t *i, size_t *k, char const *s, char c)
{
	char	**res;

	*k = 0;
	*i = 0;
	res = malloc((countword(s, c) + 1) * sizeof(char *));
	if (!res)
		return (NULL);
	return (res);
}

char	**splitcolor(char const *s, char c, size_t i, size_t j)
{
	char	**strs;
	size_t	k;

	strs = init_counter(&i, &k, s, c);
	if (!strs)
		return (NULL);
	while (s[i] == c)
		i++;
	while (s[i])
	{
		if (s[0] == ',' || (s[i] == c && s[i -1] != c))
			i++;
		j = i;
		if (s[i] == c)
			i++;
		else
			i = incre_i(s, i, c);
		strs[k] = malloc((i - j + 1) * sizeof(char));
		if (!strs[k])
			return (ft_free(strs), (NULL));
		ft_strlcpy(strs[k++], s + j, i - j + 1);
	}
	strs[k] = NULL;
	k = 0;
	return (strs);
}
