/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_slash_utils_a.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:26 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/02 15:36:59 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wildcard.h"

char	*ft_get_check_name(char *name)
{
	size_t	size;

	size = ft_strlen_str(name, 0);
	while (name[size - 1] == '/')
		size--;
	return (name + ft_getlastslash(name, size));
}

size_t	ft_getlastslash(char *pattern, size_t size)
{
	size_t	i;
	size_t	dirend;

	i = 0;
	dirend = 0;
	while (i < size)
	{
		if (pattern[i] == '/')
			dirend = i + 1;
		i++;
	}
	return (dirend);
}

size_t	ft_getfirstslash(char *pattern, size_t size)
{
	if (size == 1 && pattern[0] == '/')
		return (0);
	while (pattern[size - 1] == '/')
		size--;
	return (size);
}

int	ft_has_slasha(char *name, char *pattern, char **result, unsigned char isdir)
{
	char	*sname;
	size_t	size;
	size_t	cmp;
	int		rtn;

	size = ft_getlastslash(pattern, ft_strlen_str(pattern, '*')) - 1;
	cmp = size + 1;
	while (pattern[cmp - 1] == '/')
		cmp--;
	if (isdir == 4)
	{
		name = ft_strjoin_str(name, &pattern[cmp],
				ft_strlen_str(name, 0), size - cmp + 1);
		sname = ft_get_check_name(name);
		if (ft_strcmp_str(sname, pattern, size - cmp))
			return (free(name), 1);
		if (!name)
			return (0);
		rtn = ft_get_wildcard(name, pattern + size + 1, result);
		if (rtn != 1)
			return (free(name), rtn);
		return (free(name), 1);
	}
	return (1);
}

int	ft_has_slashb(char *name, char *pattern, char **result, unsigned char isdir)
{
	char	*sname;
	size_t	size;
	size_t	cmp;
	int		rtn;

	size = ft_getlastslash(pattern, ft_strlen_str(pattern, '*')) - 1;
	cmp = size + 1;
	while (pattern[cmp - 1] == '/')
		cmp--;
	if (isdir == 4)
	{
		name = ft_strjoin_str(name, &pattern[cmp],
				ft_strlen_str(name, 0), size - cmp + 1);
		sname = ft_get_check_name(name);
		if (!ft_strstr(sname, pattern, ft_strlen_str(sname, 0), size - cmp))
			return (free(name), 1);
		if (!name)
			return (0);
		rtn = ft_get_wildcard(name, pattern + size + 1, result);
		if (rtn != 1)
			return (free(name), rtn);
		return (free(name), 1);
	}
	return (1);
}
