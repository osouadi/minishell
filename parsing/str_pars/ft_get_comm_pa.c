/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_comm_pa.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:34:21 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:34:22 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static int	ft_type(char *text)
{
	int	n;
	int	count;

	count = ft_get_token(&text[0], 0, 0, 0);
	if (count == -1)
		return (-1);
	n = ft_check_and_token(&text[0]);
	return ((n * 2) + count);
}

static int	ft_get_new_type(int b, int *type, char *text, int *old)
{
	int	i;

	i = 0;
	if (b != 0)
	{
		if (!(*type == 0 || *type == -1 || ft_special(*type, 0)))
			return (-1);
		*type = ft_type(&text[i]);
		i += ft_get_token(&text[i], 0, 0, 0) - 1;
		if ((*old == -1 || ft_special(*old, 1)) && ft_special(*type, 0))
			return (-1);
		if (*type == -1)
			return (-1);
		return (i);
	}
	if (!ft_space(text[i]) && !ft_check_and_token(&text[i]))
	{
		if (text[i] == ')' && ft_special(*type, 1))
			return (-1);
		*type = 0;
		*old = *type;
	}
	return (i);
}

static int	ft_treatment(char *text, int *type, int i, int b)
{
	int	old;
	int	n;
	int	l;

	l = 0;
	old = *type;
	n = 0;
	i += ft_skip_space(text);
	while (text[i])
	{
		n = ft_get_l_for_p(&l, text, &i, type);
		if (n != -2)
			return (n);
		b = ft_check_and_token(&text[i]);
		n = ft_get_new_type(b, type, &text[i], &old);
		if (ft_special(*type, 0) || ft_special(*type, 1))
			l = 0;
		if (n == -1 || l == 1)
			return (-1);
		if (text[i] == ')')
			l = 1;
		i += n;
		i++;
	}
	return (i);
}

static int	ft_befor_p(char *text, int *type)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	i += ft_skip_space(&text[i]);
	if (text[i] != '(')
	{
		n = ft_treatment(&text[i], type, 0, 0);
		if (n == -1)
			return (get_start_value(&i, type), -1);
		i += n;
	}
	return (i);
}

int	ft_get_p(char *text, int n, int num, int l)
{
	static int	type = -1;
	static int	i;

	if (num == 0 && ft_rm_p(text, 0, 0) == -1)
		return (get_start_value(&i, &type), -1);
	l = ft_befor_p(&text[i], &type);
	if (l == -1)
		return (-1);
	i += l;
	if (text[i] == '(')
	{
		i++;
		n = ft_get_p(text, 0, 1, 0);
		if (n == -1)
			return (get_start_value(&i, &type), -1);
	}
	if (!text[i])
	{
		if (num == 0)
			get_start_value(&i, &type);
		return (1);
	}
	return (i);
}
