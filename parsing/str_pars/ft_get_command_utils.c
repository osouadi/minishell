/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_command_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:59 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:34:00 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static int	ft_get_c(t_others **others, t_data *data, char *text)
{
	if ((*others)->first == -1 || (*others)->i == 0)
		(*others)->first = (*others)->i;
	(*others)->c = ft_get_qout(text[(*others)->i++]);
	if ((*others)->c == ')')
	{
		data = ft_get_last(data);
		if ((data != 0 && !ft_special(data->type, 0)) || (*others)->type != 0)
			return (ft_print_errors(&text[(*others)->i], 1), -1);
	}
	(*others)->position = ft_get_position(&text[(*others)->i],
			(*others)->c, (*others)->i, text);
	if ((*others)->position == -1)
		return (ft_print_errors(text, 1), -1);
	return (1);
}

int	ft_separate_with_char_help(t_others **others,
			char *text, t_data *data, int j)
{
	int	n;

	n = 0;
	if (ft_get_c(others, data, text) == -1)
		return (-1);
	if ((*others)->position > 0
		|| ((*others)->c == '\''
			|| (*others)->c == '\"' || (*others)->c == ')'))
	{
		while (text[(*others)->i] && (*others)->position-- > 0)
			(*others)->i++;
		(*others)->i++;
	}
	if ((*others)->c == ')')
	{
		j = ft_skip_space(&text[(*others)->i]);
		if (!ft_other_token(text[(*others)->i + j])
			&& text[(*others)->i + j] != '\0')
			return (ft_print_errors(&text[(*others)->i], 1), -1);
		while (text[(*others)->i + j + n] == '&')
			n++;
		if (n != 0 && n != 2)
			return (ft_print_errors(&text[(*others)->i], 1), -1);
	}
	return (1);
}

int	ft_get_s(char *text, t_others **others, int n)
{
	char	*s;

	s = ft_strdup(&text[(*others)->first], ((*others)->i - (*others)->first));
	if (!s)
		return (0);
	if ((*others)->c != 0 || ft_is_it_in(s, '$'))
	{
		(*others)->init->c = (*others)->c;
		(*others)->str = s;
	}
	if (!(*others)->str)
		return (0);
	return (n);
}

int	ft_get_chr(char chr, t_others **others, char *text, int n)
{
	if ((chr != 0 && (*others)->c && chr != (*others)->c))
	{
		n = ft_get_s(text, others, 1);
		if (n != 1 && n != 4)
			return (ft_print_errors(&text[(*others)->i], 1), n);
		(*others)->string = ft_strjoin((*others)->string,
				(*others)->str, 0, 0);
		if (!(*others)->string)
			return (0);
		return (2);
	}
	else if (chr && (*others)->c && chr == (*others)->c)
	{
		(*others)->i++;
		(*others)->position = ft_get_position(&text[(*others)->i],
				(*others)->c, (*others)->i, text);
		if ((*others)->position == -1)
			return (ft_print_errors(text, 1), -1);
		if ((*others)->position > 0 || ((*others)->c == '\'' || chr == '\"'))
			while ((*others)->position > 0 && text[(*others)->i++])
				(*others)->position--;
	}
	return (1);
}

char	ft_check_chr(char *text, t_others **others, char chr)
{
	int	j;

	j = 0;
	chr = 0;
	while (text[(*others)->i + j]
		&& !ft_space(text[(*others)->i + j]) && chr == 0)
	{
		chr = ft_get_qout(text[(*others)->i + j]);
		j++;
	}
	return (chr);
}
