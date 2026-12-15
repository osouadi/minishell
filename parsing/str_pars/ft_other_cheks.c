/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_other_cheks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:32:49 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:32:54 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_check_and_token(char *dest)
{
	int		i;
	int		n;
	char	*str;

	n = 0;
	str = "<>|&";
	i = 0;
	while (str[i])
	{
		if (str[i] == dest[0])
		{
			while (dest[n] && dest[n] == '&')
				n++;
			if (str[i] == '&' && n == 2)
				return (i + 1);
			else if (str[i] == '&')
				return (0);
			return (i + 1);
		}
		i++;
	}
	return (0);
}

int	ft_get_l_for_p(int *l, char *text, int *i, int *type)
{
	if (*type != 0 && *type != -1 && text[*i] == ')')
		return (-1);
	if (*l == 1)
	{
		if (*type != -1 && *type != 0)
			return (-1);
		*i += ft_skip_space(&text[*i]);
		if (!text[*i])
			return (*i);
		if (text[*i] == ')')
			*l = 0;
	}
	if (text[*i] == '(')
	{
		if (ft_special(*type, 1) || *type == 0)
			return (-1);
		else
			return (*i);
	}
	return (-2);
}

int	ft_special(int type, int w)
{
	if (w == 1)
		return (type == 5 || type == 3 || type == 4 || type == 6);
	return (type == 7 || type == 8 || type == 10);
}
