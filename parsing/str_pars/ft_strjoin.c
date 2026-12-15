/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:31:49 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:31:50 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

char	ft_get_rv(char chr)
{
	if (chr == '(')
		return (')');
	else
		return ('(');
	return (0);
}

int	ft_get_position(char *text, char c, size_t l, char *str)
{
	size_t	i;
	size_t	n;

	i = 0;
	n = 0;
	if (l >= 2)
		n = 2;
	if (c == ')')
	{
		if (n != 0 && ft_is_alpha(str[l - n]))
			return (-1);
		if (ft_get_p(text, 0, 0, 0) == -1)
			return (-1);
		else
			return (ft_last_str(text, 0));
	}
	while (text[i])
	{
		if (text[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_join_with_char(char *s1, char c)
{
	char	*dest;
	int		i;

	i = 0;
	if (!ft_get_all((void **)&dest, (ft_strlen(s1) + 2), 0))
		return (0);
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	dest[i++] = c;
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char *s1, char *s2, int i, int j)
{
	char	*dest;

	if (!s1 && !s2)
		return (ft_strdup("", 0));
	else if (!s1 && s2)
		return (ft_strdup(s2, ft_strlen(s2)));
	else if (s1 && !s2)
		return (ft_strdup(s1, ft_strlen(s1)));
	if (!ft_get_all((void **)&dest, (ft_strlen(s1) + ft_strlen(s2) + 1), 0))
		return (0);
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		dest[i] = s2[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return (dest);
}
