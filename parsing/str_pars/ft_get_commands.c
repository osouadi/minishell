/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_commands.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:21 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:33:22 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_check_segment(char *str)
{
	int	i;
	int	size;

	size = 0;
	i = 0;
	while (str[size] && str[size] != '+' && str[size] != '=')
		size++;
	if (size == 0)
		size = 1;
	while (i < size)
	{
		if (i == 0 && (str[i] >= '0' && str[i] <= '9'))
			return (0);
		if (!((str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'A' && str[i] <= 'Z') || str[i] == '_'
				|| (str[i] >= 'a' && str[i] <= 'z')))
			return (0);
		i++;
	}
	if (str[size] == '+' && str[size + 1] != '=')
		return (0);
	return (1);
}

static int	ft_get_from_position(char *text, t_others **others, char chr)
{
	int		j;

	j = 1;
	while (text[(*others)->i] && !ft_space(text[(*others)->i])
		&& !ft_other_token(text[(*others)->i]))
	{
		chr = ft_get_qout(text[(*others)->i]);
		if (text[(*others)->i] == '$')
		{
			chr = ft_check_chr(text, others, chr);
			if (chr != 0 && chr == (*others)->c)
				chr = ft_get_char_rv((*others)->c);
		}
		j = ft_get_chr(chr, others, text, 1);
		if (j == 2)
			return (2);
		if (j != 1)
			return (j);
		(*others)->i++;
	}
	return (j);
}

static int	ft_separate_with_char(t_others **others
		, t_data **data, char *text, int j)
{
	int		s;

	s = 0;
	if (ft_separate_with_char_help(others, text, *data, 0) == -1)
		return (-1);
	s = ft_get_from_position(text, others, 0);
	if (s == 2)
		return (1);
	else if (s == -1)
		return (-1);
	if ((*others)->c == ')')
		(*others)->type = 1337;
	j = ft_get_s(text, others, 1);
	if (j != 1)
		return (j);
	if ((*others)->string != 0)
	{
		(*others)->str = ft_strjoin((*others)->string,
				(*others)->str, 0, 0);
		(*others)->string = 0;
	}
	return (ft_separate_env((*others)->str, data, others, 0));
}

static int	ft_separate(char *text, t_data **data, t_others **others)
{
	int	n;

	n = 0;
	while (text[(*others)->i])
	{
		if (text[(*others)->i] && !ft_get_qout(text[(*others)->i]))
		{
			n = ft_get(others, text, data, 0);
			if (n != 1)
				return (n);
		}
		else if (text[(*others)->i] && ft_get_qout(text[(*others)->i]))
		{
			n = ft_separate_with_char(others, data, text, 0);
			if (n != 1)
				return (n);
			(*others)->first = -1;
		}
	}
	return (1);
}

int	ft_get_comands(char *text, t_data **data, t_table **item, t_others **others)
{
	int		n;

	*data = 0;
	if (text == 0)
		return (0);
	if (!ft_get_all((void **)others, sizeof(t_others), 0))
		return (0);
	ft_init(others, item);
	n = ft_separate(text, data, others);
	if (n != 1)
		return (*data = 0, n);
	return (1);
}
