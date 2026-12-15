/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:08 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:51:09 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_str.h"

static size_t	ft_countwords(char *str, char target)
{
	size_t	count;

	if (!str)
		return (0);
	count = 0;
	while (*str)
	{
		while (*str == target)
			str++;
		if (*str)
			count++;
		while (*str && *str != target)
			str++;
	}
	return (count);
}

void	ft_free_str(char **words)
{
	size_t	i;

	if (!words)
		return ;
	i = 0;
	while (words[i])
	{
		free(words[i]);
		i++;
	}
	free(words);
}

static char	*ft_add_addon(char *s1, char *s2)
{
	char	*new;

	if (!s1)
		return (NULL);
	if (!s2)
		return (s1);
	new = ft_strjoin_str(s1, s2, ft_strlen_str(s1, 0), ft_strlen_str(s2, 0));
	if (!new)
		return (free(s1), NULL);
	return (free(s1), new);
}

char	**ft_split_str(char *str, char target, char *addon)
{
	size_t	nwords;
	char	**words;
	size_t	i;
	size_t	nword;

	nwords = ft_countwords(str, target);
	words = malloc((nwords + 1) * sizeof(char *));
	if (!words)
		return (NULL);
	i = 0;
	while (i < nwords)
	{
		while (*str == target)
			str++;
		nword = ft_strlen_str(str, target);
		words[i] = ft_add_addon(ft_strdup_str(str, nword), addon);
		if (!words[i])
			return (ft_free_str(words), NULL);
		str += nword;
		i++;
	}
	words[i] = NULL;
	return (words);
}
