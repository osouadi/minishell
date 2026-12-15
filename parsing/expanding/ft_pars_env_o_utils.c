/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pars_env_o_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:30:46 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:30:48 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_get_env_cpy(t_others **others, char *result, char **text)
{
	char	*string;

	string = ft_get_value((*others)->item, result);
	if (string)
	{
		*text = ft_strdup(string, ft_strlen(string));
		if (!*text)
			return (0);
		(ft_replace(*text, '"', -2), ft_replace(*text, '\'', -1));
	}
	else
		*text = 0;
	return (1);
}

void	ft_replace(char *str, char from, char to)
{
	size_t	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		if (str[i] == from)
			str[i] = to;
		i++;
	}
}

int	ft_get_join_char(char *str, t_others **others, char **dest)
{
	char	b;

	b = ft_special_chars(str[((*others)->init)->i]);
	if (((*others)->init->end + 1) % 2 != 0
		&& (!str[(*others)->init->i] || b != 0))
	{
		if (ft_num_qout(&str[((*others)->init)->i],
				b, (*others)->init->boo) % 2 != 0
			&& ((*others)->init)->boo % 2 == 0)
		{
			*dest = ft_join_with_char("$", b);
			if (!*dest)
				return (0);
			if (b != 0)
				(*others)->init->i++;
		}
	}
	return (1);
}
