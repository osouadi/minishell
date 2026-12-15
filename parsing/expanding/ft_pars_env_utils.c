/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pars_env_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:27:31 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:27:33 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_get_size_result(char *text, t_others **others, int boo, int *n)
{
	int	j;

	j = 0;
	(*others)->old = ((*others)->init)->i;
	if (text[0] == '(' || text[0] == ')')
		return (-1);
	if (boo % 2 != 0)
	{
		while (text[j] && text[j] != '\'')
		{
			j++;
			((*others)->init)->i++;
		}
		return ((*others)->old = ((*others)->init)->i + j, j);
	}
	while (text[j] && ft_alpha_num(text[j]) && *n == 0)
	{
		if (text[j] >= '0' && text[j] <= '9' && j == 0)
			(*n)++;
		j++;
		((*others)->init)->i++;
	}
	(*others)->old = (*others)->old + j;
	return (j);
}

static int	get_str_no_qout(char *str, char **dest, size_t *l, size_t size)
{
	size_t	i;
	char	c;
	int		n;

	i = 0;
	n = 0;
	c = ft_get_qout(str[i++]);
	while (str[i] && i < size)
	{
		if ((str[i] == c && n == 0) || !str[i])
		{
			if (str[i])
				i++;
			break ;
		}
		else
			(*dest)[(*l)++] = str[i];
		i++;
	}
	return (i);
}

static void	ft_remove_qoutes(char *str, size_t size, char **dest, size_t i)
{
	size_t	l;
	char	c;

	l = 0;
	c = 0;
	while (str[i] && i < size)
	{
		c = ft_get_qout(str[i]);
		if (c != 0 && c != '(' && c != ')')
		{
			i += get_str_no_qout(&str[i], dest, &l, size);
			c = 0;
		}
		else
		{
			if (!str[i])
				break ;
			(*dest)[l++] = str[i++];
		}
		if (!str[i])
			break ;
	}
	(*dest)[l] = 0;
}

int	ft_strdup_str_env(char *str, size_t size, size_t i, char **dest)
{
	char	c;
	int		l;

	l = 0;
	if (!str)
		return (*dest = 0, 1);
	while (str[i + l] && i + l < size)
	{
		c = ft_get_qout(str[i + l]);
		if (c != 0 && c != '(' && c != ')')
		{
			if (c == str[i + l])
				l++;
			while (str[i + l] && str[i + l] != c)
				i++;
			if (str[i + l] == c)
				l++;
			c = 0;
		}
		else
			i++;
	}
	if (!ft_get_all((void **)dest, ((ft_strlen(str) - l) + 1), 0))
		return (0);
	return (ft_remove_qoutes(str, size, dest, 0), 1);
}

int	ft_get_str_env(char	*rtn, t_data **data, size_t n, t_others **others)
{
	char	*str;
	t_data	*new;
	char	*home;
	int		l;

	str = ft_strdup(rtn, n);
	if (!str)
		return (0);
	l = ft_strcmp_str(str, "~/", 2);
	if (!ft_strcmp_str(str, "~", 2) || !l)
	{
		home = ft_get_value((*others)->item, "HOME");
		str = ft_strjoin(home, str + 1, 0, 0);
		if (!str)
			return (0);
	}
	new = ft_new_list(str, (*others)->type);
	if (!new)
		return (0);
	(*others)->type = 0;
	ft_add_list_back(data, new);
	return (1);
}
