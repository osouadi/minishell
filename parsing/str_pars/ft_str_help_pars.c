/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_help_pars.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:30:04 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:30:06 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_space_in(char *str, size_t i, char c)
{
	if (!str)
		return (0);
	while (str[i])
	{
		c = ft_get_qout(str[i]);
		if (c != 0)
		{
			i++;
			while (str[i])
			{
				if (str[i] == c)
					break ;
				i++;
			}
			c = 0;
		}
		if (!str[i])
			return (0);
		i++;
		if (ft_space(str[i]))
			return (1);
	}
	return (0);
}

static int	ft_get_help(t_others **others, char *text, t_data **data)
{
	if ((*others)->first == -1 || (*others)->i == 0)
		(*others)->first = (*others)->i;
	if ((ft_space(text[(*others)->i])
			|| ft_get_token(&text[(*others)->i], 0, 0, 0))
		&& ((*others)->i != 0) && !ft_space(text[(*others)->i - 1])
		&& !(*others)->c && (*others)->i != 0)
	{
		if (!ft_get_string(data, text, others))
			return (0);
	}
	if ((*others)->c)
		(*others)->c = 0;
	return (1);
}

static int	ft_get_from_type(int j, char *text
		, t_others **others, t_data **data)
{
	char		*str;
	t_data		*new;

	str = 0;
	(*others)->type = (ft_get_type(text[0], 0) * 2) + j;
	if ((*others)->type == 4)
		(*others)->hd++;
	if ((*others)->hd > 16)
		return (ft_print_errors("maximum here-document count exceeded", 0), 0);
	if (!(*data) && ((*others)->type == 10
			|| (*others)->type == 8 || (*others)->type == 7))
		return ((ft_print_errors(text, 1), -1));
	if ((*others)->type == 10 || (*others)->type == 8 || (*others)->type == 7)
	{
		str = ft_strdup(text, j);
		if (!str)
			return (0);
		new = ft_new_list(str, (*others)->type);
		if (!new)
			return (0);
		ft_add_list_back(data, new);
		(*others)->type = 0;
	}
	return (1);
}

int	ft_get(t_others **others, char *text, t_data **data, int j)
{
	int		n;

	if (!ft_get_help(others, text, data))
		return (0);
	j = ft_get_token(&text[(*others)->i], 0, 0, 0);
	if (j != 0)
	{
		if (j == -1)
			return (ft_print_errors(&text[(*others)->i], 1), -1);
		n = ft_get_from_type(j, &text[(*others)->i], others, data);
		if (n != 1)
			return (n);
		(*others)->i += j - 1;
		(*others)->first = -1;
	}
	(*others)->i++;
	if (!text[(*others)->i] && !(*others)->c
		&& !ft_space(text[(*others)->i - 1]))
	{
		if (!ft_get_string(data, text, others))
			return (0);
	}
	return (1);
}

char	*ft_remove_token(char *str, int i, int j)
{
	size_t	l;
	char	*dest;

	l = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '$')
			l++;
		i++;
	}
	i = 0;
	if (!ft_get_all((void **)&dest, (ft_strlen(str) - l + 1), 0))
		return (0);
	while (str[i + j])
	{
		while (str[i + j] == '$')
			j++;
		dest[i] = str[i + j];
		i++;
	}
	dest[i] = 0;
	return (dest);
}
