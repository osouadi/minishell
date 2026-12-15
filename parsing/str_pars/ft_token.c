/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_token.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:30:31 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:30:33 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_space(char c)
{
	return (c == ' ' || c == '	');
}

int	ft_other_token(char c)
{
	int		i;
	char	*str;

	str = "<>|&";
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (i + 1);
		i++;
	}
	return (0);
}

static int	ft_get_token_help(char *text, int j, int n)
{
	int	i;

	i = 0;
	while (text[i + j])
	{
		if (!text[i + j]
			|| (ft_other_token(text[i + j]) && !ft_space(text[i + j])))
		{
			while (text[i + j + n] && text[i + j + n] == '&')
				n++;
			if (n >= 2)
				return (-1);
			if (ft_other_token(text[i + j]) && text[i + j] != '&')
				return (-1);
			n = 0;
		}
		if ((!ft_other_token(text[i + j]) && !ft_space(text[i + j]))
			|| text[i + j] == '&')
			break ;
		i++;
	}
	if (!text[i + j])
		return (-1);
	return (j);
}

static int	ft_get_j(char *text, int l, char c, int j)
{
	if (c == '&' && j == 1)
		return (0);
	else if (c == '|' || c == '&')
	{
		while (text[l + j])
		{
			l += ft_skip_space(&text[l + j]);
			if (!text[l + j])
				break ;
			if (!ft_check_and_token(&text[l + j]))
				return (j);
			else if (ft_check_and_token(&text[l + j]))
				break ;
			l++;
		}
		if (!text[l + j])
			return (-1);
		l = ft_other_token(text[l + j]) - 1;
		if (l == 2 || l == 3)
			return (-1);
		else
			return (j);
	}
	return (ft_get_token_help(text, j, 0));
}

int	ft_get_token(char *text, int l, int i, int j)
{
	char	*str;

	str = "><|&";
	while (str[i])
	{
		if (text[j] == str[i])
		{
			while (text[j] == str[i])
			{
				if (j >= 2)
					return (-1);
				j++;
			}
			if (j <= 2 && j != 0)
				return (ft_get_j(text, l, str[i], j));
		}
		i++;
	}
	return (0);
}
