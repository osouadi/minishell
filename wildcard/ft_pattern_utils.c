/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pattern_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:23 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/08 13:34:40 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wildcard.h"

static int	ft_check_link(char *pattern, char *name[2],
		char **result, size_t i[2])
{
	size_t	size;

	size = ft_strlen_str(&pattern[i[0]], '*');
	if (i[0] == 0)
	{
		if (ft_strcmp_str(name[1], &pattern[i[0]],
				ft_getfirstslash(&pattern[i[0]], size)))
			return (0);
		if (ft_strchr_str(&pattern[i[0]], size, '/'))
			return (ft_has_slasha(name[0], &pattern[i[0]], result, i[1]) - 1);
		name[1] += size;
	}
	else
	{
		name[1] = ft_strstr(name[1], &pattern[i[0]],
				ft_strlen_str(name[1], 0),
				ft_getfirstslash(&pattern[i[0]], size));
		if (!name[1])
			return (0);
		name[1] += 1;
		if (ft_strchr_str(&pattern[i[0]], size, '/'))
			return (ft_has_slashb(name[0], &pattern[i[0]], result, i[1]) - 1);
	}
	return (1);
}

static int	ft_check_equal(char *pattern, char *name[2],
		char **result, size_t i[2])
{
	size_t	size;
	int		check;

	size = ft_strlen_str(&pattern[i[0]], '*');
	if (!pattern[i[0] + size])
	{
		if (!ft_check_for_end(name[1], &pattern[i[0]], size))
			return (0);
	}
	else
	{
		check = ft_check_link(pattern, name, result, i);
		if (check <= 0)
			return (check);
		if (check == 129)
			return (check + 1);
	}
	return (i[0] += size, 1);
}

int	ft_check_pattern(char *name[2],
		char *pattern, char **result, unsigned char isdir)
{
	size_t	i[2];
	int		check;

	i[0] = 0;
	i[1] = isdir;
	*result = NULL;
	while (pattern[i[0]])
	{
		while (pattern[i[0]] == '*')
			i[0] += 1;
		if (!pattern[i[0]])
			break ;
		check = ft_check_equal(pattern, name, result, i);
		if (check <= 0)
			return (check + 1);
		if (check == 130)
			return (130);
	}
	if (pattern[i[0] - 1] == '/')
		*result = ft_add_dir_end(name[0], pattern, i[0]);
	else
		*result = ft_strdup_str(name[0], ft_strlen_str(name[0], 0));
	if (!*result)
		return (0);
	return (1);
}
