/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_new_data_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:29:23 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:29:24 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_read_ndata(t_data *ndata, int type)
{
	t_data	*data;
	int		count;

	count = 0;
	data = ndata;
	while (data)
	{
		count++;
		if (count > 1 && (type == 3 || type == 5 || type == 6))
		{
			ndata->content = 0;
			return (ft_printf(2, "bash: *: ambiguous redirect\n", 0), 0);
		}
		data = data->next;
	}
	if (type == 3 || type == 5 || type == 6)
		ndata->type = type;
	return (1);
}

int	ft_get_new_content(char **content, t_data **ndata, t_others **nothers)
{
	int	n;

	n = ft_get_wildcard(0, *content, content);
	if (n != 1)
		return (n);
	if (!*content)
		return (1);
	if (!ft_separate_env(*content, ndata, nothers, 0))
		return (free(*content), 0);
	return (2);
}

int	ft_other_returns(t_data **l, int n, char *content)
{
	int	i;

	i = 0;
	if (!n)
		return (0);
	else if (n == 5)
		(*l)->content = NULL;
	if (n != 1 && ((*l)->type == 5 || (*l)->type == 6 || (*l)->type == 3))
		return (ft_printf(2, "bash: %s: ambiguous redirect\n", &content), 1);
	if (ft_space_in((*l)->content, 0, '"'))
	{
		while (n != 5 && (*l)->content[i] && (*l)->type != 0)
		{
			if (ft_space((*l)->content[i]))
			{
				(*l)->content = NULL;
				ft_printf(2, "bash: %s: ambiguous redirect\n", &content);
				return (1);
			}
			i++;
		}
	}
	return (1);
}

int	ft_applay_separate(t_data *data, int *n)
{
	t_data	*head;

	head = data;
	while (head)
	{
		if (head->type == 0)
			break ;
		head = head->next;
	}
	if (head && head->content != 0)
	{
		if ((*n != 2 && !ft_strcmp_str("export",
					head->content, 7)))
			*n = 3;
	}
	return (1);
}
