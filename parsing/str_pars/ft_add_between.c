/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_between.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:28:41 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:28:44 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_add_between(t_data **befor, t_data *after, t_data *ndata, t_data **data)
{
	t_data	*last;

	last = ft_get_last(ndata);
	if (*befor != 0)
		(*befor)->next = ndata;
	else
		*data = ndata;
	last->next = after;
	*befor = last;
	return (1);
}

int	ft_true_f(char *str, int i)
{
	char	c;

	if (!ft_is_it_in(str, '*'))
		return (0);
	while (str[i])
	{
		c = ft_get_qout(str[i]);
		if (c != 0 && c != '(' && c != ')')
		{
			while (str[i] && str[i] != c)
			{
				if (str[i] == '*')
					return (0);
				i++;
			}
			if (str[i] == c)
				i++;
			if (!str[i])
				return (0);
			c = 0;
		}
		i++;
	}
	return (1);
}

int	ft_mstru(t_data **ndata, t_others **nothers)
{
	*ndata = 0;
	*nothers = 0;
	if (!ft_get_all((void **)nothers, sizeof(t_others), 0))
		return (0);
	if (!ft_init(nothers, ft_envirement()))
		return (0);
	return (1);
}

int	ft_apply_remove(t_data *l, t_data **befor)
{
	char	*content;

	if (!ft_strdup_str_env(l->content, ft_strlen(l->content), 0, &content))
		return (0);
	(ft_replace(content, -2, '"'), ft_replace(content, -1, '\''));
	l->content = content;
	*befor = l;
	return (1);
}

int	ft_apply_parsing(t_data *l, t_data **befor, t_data *after, t_data **data)
{
	t_others	*nothers;
	t_data		*ndata;
	char		*content;
	int			n;

	if (!ft_mstru(&ndata, &nothers))
		return (0);
	content = l->content;
	if (!content)
		return (1);
	if (ft_true_f(content, 0))
	{
		if (ft_is_it_in(content, '\'') || ft_is_it_in(content, '"'))
			if (!ft_strdup_str_env(content, ft_strlen(content), 0, &content))
				return (0);
		l->content = content;
		n = ft_get_new_content(&content, &ndata, &nothers);
		if (n != 2)
			return (n);
		if (!ft_read_ndata(ndata, l->type))
			return (l->content = 0, free(content), 1);
		return (free(content), ft_add_between(befor, after, ndata, data));
	}
	return (ft_apply_remove(l, befor));
}
