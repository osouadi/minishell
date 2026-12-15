/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_comm_pa_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:34:10 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:34:11 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_skip_space(char *text)
{
	int	i;

	i = 0;
	while (text[i] && ft_space(text[i]))
		i++;
	return (i);
}

int	ft_rm_p(char *text, int l, int n)
{
	static int	i;

	i += ft_skip_space(&text[i]);
	if ((l == 0 && !text[i]) || text[i] == ')')
		return (-1);
	if (text[i] != '(')
	{
		i += ft_skip_space(&text[i]);
		while (text[i] && text[i] != '(')
			i++;
	}
	if (text[i] == '(')
	{
		i++;
		n = ft_rm_p(text, 1, 0);
		if (n == -1)
			return (-1);
	}
	if (!text[i])
	{
		if (l == 0)
			i = 0;
		return (1);
	}
	return (i);
}

int	ft_get_ather_qo(char *text)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (text[i])
	{
		if (text[i] == '(')
			n++;
		else if (n == 0 && text[i] == ')')
			return (i);
		else if (n != 0 && text[i] == ')')
			n--;
		i++;
	}
	return (-1);
}

int	ft_last_str(char *text, int n)
{
	int	i;

	i = 0;
	while (text[i])
	{
		if (text[i] == '(')
			n++;
		if (n == 0 && text[i] == ')')
			return (i);
		if (n != 0 && text[i] == ')')
			n--;
		i++;
	}
	return (-1);
}
