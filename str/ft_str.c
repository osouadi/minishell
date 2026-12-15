/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:14 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:51:15 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_str.h"

size_t	ft_strlen_str(char *str, int c)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] && str[i] != (char)c)
		i++;
	return (i);
}

char	*ft_strchr_str(char *str, size_t size, int c)
{
	size_t	i;

	i = 0;
	while (i < size && str[i])
	{
		if (str[i] == (char)c)
			return (str + i);
		i++;
	}
	return (NULL);
}

int	ft_strcmp_str(char *s1, char *s2, size_t size)
{
	size_t	i;

	i = 0;
	if (s1 == s2)
		return (0);
	while (s1[i] && i < size && s1[i] == s2[i])
		i++;
	if (i == size)
		return (0);
	return (s1[i] - s2[i]);
}

void	ft_strfill(char	*str, int c, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		str[i] = (char)c;
		i++;
	}
	str[i] = 0;
}
