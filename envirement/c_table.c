/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_table.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:35 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:06:44 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

static t_table	*ft_initrow(char *key, char *value, int visibility)
{
	t_table	*row;

	row = malloc(sizeof(t_table));
	if (!row)
		return (NULL);
	row->key = key;
	row->value = value;
	row->visibility = visibility;
	row->next = NULL;
	return (row);
}

char	*ft_get_value(t_table *env, char *key)
{
	t_table	*row;

	row = ft_getrow(env, key);
	if (!row || row->visibility == 1)
		return (NULL);
	return (row->value);
}

static t_table	*ft_getrowbefor(t_table	*table, char *key)
{
	t_table	*befor;

	befor = NULL;
	while (table)
	{
		if (ft_strcmp_str(table->key, key, ft_strlen_str(key, 0) + 1) < 0
			&& (!befor || ft_strcmp_str(table->key, befor->key,
					ft_strlen_str(befor->key, 0) + 1) > 0))
			befor = table;
		table = table->next;
	}
	return (befor);
}

int	ft_addrow(t_table **table, char *key, char *value, int visibility)
{
	t_table	*tmp;
	t_table	*befor;

	tmp = ft_getrow(*table, key);
	if (tmp)
		return (free(tmp->value),
			tmp->value = value, tmp->visibility = visibility, 1);
	tmp = ft_initrow(key, value, visibility);
	if (!tmp)
		return (0);
	befor = ft_getrowbefor(*table, key);
	if (!befor)
	{
		tmp->next = *table;
		*table = tmp;
	}
	else
	{
		tmp->next = befor->next;
		befor->next = tmp;
	}
	return (1);
}

void	ft_removerow(t_table **table, char *key)
{
	t_table	*befor;
	t_table	*after;
	t_table	*mid;

	mid = ft_getrow(*table, key);
	if (!mid)
		return ;
	befor = ft_getrowbefor(*table, key);
	after = mid->next;
	free(mid->key);
	free(mid->value);
	free(mid);
	if (befor)
		befor->next = after;
	else
		*table = after;
}
