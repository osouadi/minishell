/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:29:47 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:29:49 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_strcmp_pars(char *str)
{
	int	i;

	i = 0;
	if (!ft_is_alpha(str[0]))
	{
		while (str[i])
		{
			if (str[i] == '$')
				return (1);
			i++;
		}
	}
	return (0);
}

char	ft_special_chars(char c)
{
	if (c != '?' && !ft_alpha_num(c))
		return (c);
	return (0);
}

int	check_node_count(int type)
{
	return (type == 8 || type == 10 || type == 7);
}

int	ft_alpha_num(char c)
{
	return (((c >= 'a' && c <= 'z')
			|| (c >= 'A' && c <= 'Z')
			|| c == '_' || (c >= '0' && c <= '9'))
	);
}

int	ft_is_alpha(char c)
{
	return (((c >= 'a' && c <= 'z')
			|| (c >= 'A' && c <= 'Z')
			|| c == '_'));
}
