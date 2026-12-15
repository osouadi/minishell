/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_slash_utils_b.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:29 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/03 14:44:02 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wildcard.h"

int	ft_check_for_end(char *name, char *pattern, size_t p_size)
{
	size_t	n_size;

	n_size = ft_strlen_str(name, 0);
	while (pattern[p_size - 1] == '/')
		p_size--;
	if (p_size > n_size)
		return (0);
	return (!ft_strcmp_str(&name[n_size - p_size], pattern, p_size));
}

char	*ft_add_dir_end(char *name, char *pattern, size_t size)
{
	size_t	i;

	i = 0;
	while (pattern[size - i - 1] == '/')
		i++;
	name = ft_strjoin_str(name, &pattern[size - i], ft_strlen_str(name, 0), i);
	return (name);
}

int	ft_choose_visibilty(char *pattern)
{
	int	inv;

	inv = 0;
	if (pattern[0] == '.')
		inv += 1;
	if (pattern[ft_strlen_str(pattern, 0) - 1] == '/')
		inv += 2;
	return (inv);
}

int	ft_check_for_visibility(char *name, unsigned char isdir, int visibility)
{
	if (((!visibility || visibility == 2) && name[0] == '.')
		|| ((visibility == 1 || visibility == 3) && name[0] != '.')
		|| (visibility >= 2 && isdir != 4))
		return (0);
	return (1);
}

int	ft_treat_if_here(char *ishere, char **result)
{
	char	*tmp;

	tmp = ft_mix(*result, ishere);
	free(*result);
	if (!tmp)
		return (0);
	*result = tmp;
	return (1);
}
