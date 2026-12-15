/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:31:03 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:31:05 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_check(char *text)
{
	int	i;

	i = 0;
	while (text[i])
	{
		if (!ft_space(text[i]))
			return (0);
		i++;
	}
	return (-1);
}

int	ft_is_it_in(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	ft_get_type(char c, int i)
{
	char	*str;

	str = "<>|&";
	while (str[i])
	{
		if (str[i] == c)
			return (i + 1);
		i++;
	}
	return (0);
}

char	ft_get_qout(char c)
{
	int		i;
	char	*text;

	i = 0;
	text = "\"\'()";
	while (text[i])
	{
		if (text[i] == c)
		{
			if (c == '(')
				c = ')';
			return (c);
		}
		i++;
	}
	return (0);
}

char	ft_get_char_rv(char c)
{
	if (c == '\'')
		return ('"');
	else if (c == '(')
		return (')');
	else
		return ('\'');
	return (0);
}
