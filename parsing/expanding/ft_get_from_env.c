/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_from_env.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:29:29 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:29:31 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static void	ft_get_boo(t_others **others, char *str, int k)
{
	(*others)->init->boo = 0;
	while (str[k] && k < (*others)->init->i)
	{
		if (str[k] == '\"')
		{
			k++;
			while (str[k] && k < (*others)->init->i && str[k] != '"')
				k++;
			if (k == (*others)->init->i)
				break ;
		}
		if (str[k] == '\'')
		{
			k++;
			while (str[k] && k < (*others)->init->i && str[k] != '\'')
				k++;
			if (k == (*others)->init->i)
			{
				(*others)->init->boo = 1;
				break ;
			}
		}
		k++;
	}
}

static int	ft_get_env_help(t_others **others, char *str, char **rtn, int j)
{
	if (((*others)->init)->first != -1)
	{
		if (ft_join_with_string(others, str, rtn, 1) == 0)
			return (0);
		if (((*others)->init)->string)
			((*others)->init)->string = 0;
		((*others)->init)->first = -1;
	}
	(*others)->init->end = 0;
	while (str[((*others)->init)->i] && str[((*others)->init)->i] == '$'
		&& !ft_space(str[((*others)->init)->i])
		&& ((*others)->init->boo % 2) == 0)
	{
		((*others)->init)->i++;
		((*others)->init)->end++;
	}
	j = ft_get_rtn(others, str, rtn);
	if (j == 0)
		return (0);
	else if (j == -1)
		return (-1);
	return (1);
}

static int	ft_incremention(t_others **others, char *str, char **rtn)
{
	if (!str[((*others)->init)->i])
	{
		*rtn = ft_strdup(str, ft_strlen(str));
		if (!*rtn)
			return (0);
	}
	if (str[((*others)->init)->i] == '$')
	{
		((*others)->init)->i++;
		ft_get_boo(others, str, 0);
		if (ft_get_env_help(others, str, rtn, 0) == -1)
			return (-1);
	}
	else if (((*others)->init)->first == -1)
		((*others)->init)->first = ((*others)->init)->i;
	else
		((*others)->init)->i++;
	return (1);
}

static int	ft_join_rtn(t_others **others, char *str, char **rtn)
{
	if (((*others)->init)->first >= 0)
	{
		((*others)->init)->string = ft_strdup(
				&str[((*others)->init)->first],
				(((*others)->init)->i - 1));
	}
	else
		((*others)->init)->string = ft_strdup("", 0);
	if (!((*others)->init)->string)
		return (0);
	*rtn = ft_strjoin(*rtn, ((*others)->init)->string, 0, 0);
	if (((*others)->init)->string)
		((*others)->init)->string = 0;
	return (1);
}

int	ft_get_env(char *str, t_others **others, char **rtn)
{
	size_t	m;
	size_t	n;

	*rtn = 0;
	n = 0;
	while (str[((*others)->init)->i])
	{
		m = ft_incremention(others, str, rtn);
		if (m != 1)
			return (m);
		if (!(str[((*others)->init)->i] && ((*others)->init)->first != -1))
		{
			n = ft_join_rtn(others, str, rtn);
			if (n != 1)
				return (n);
		}
	}
	ft_re_init(&(*others)->init);
	if (!*rtn[0])
		return (5);
	return (1);
}
