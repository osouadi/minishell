/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:31:57 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:31:59 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_num_qout(char *str, char c, int boo)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	if (c != '\'' && c != '"')
		return (1);
	if (boo % 2 != 0)
		c = '\'';
	else
		c = '"';
	while (str[i])
	{
		if (str[i] == c)
			n++;
		i++;
	}
	return (n);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	while (str[i])
		i++;
	return (i);
}

int	ft_strdup_env(char *str, size_t size, char **dest, int boo)
{
	int		n;
	size_t	i;

	n = 0;
	i = 0;
	if (!str)
		return (0);
	if (boo % 2 != 0)
		size++;
	if (!ft_get_all((void **)dest, (size + 1), 0))
		return (0);
	while (str[i] && i < size)
	{
		if (str[i] >= '0' && str[i] <= '9' && i == 0)
			n++;
		if (boo % 2 == 0 && !ft_alpha_num(str[i]))
			break ;
		(*dest)[i] = str[i];
		i++;
		if (n != 0)
			break ;
	}
	(*dest)[i] = 0;
	return (1);
}

char	*ft_strdup(char *str, size_t size)
{
	char	*dest;
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	dest = 0;
	if (!ft_get_all((void **)&dest, (size + 1), 0))
		return (0);
	while (str[i] && i < size)
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = 0;
	return (dest);
}

int	ft_get_string(t_data **data, char *text, t_others **others)
{
	char	*str;

	str = ft_strdup(&text[(*others)->first],
			(*others)->i - (*others)->first);
	if (!str)
		return (0);
	if (ft_separate_env(str, data, others, 0) == 0)
		return (0);
	(*others)->first = -1;
	return (1);
}
