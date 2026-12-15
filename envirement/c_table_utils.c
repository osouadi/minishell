/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_table_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:25 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:48:26 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

void	ft_destroytable(t_table **tables)
{
	t_table	*tmp;
	t_table	*table;

	table = *tables;
	while (table)
	{
		tmp = table->next;
		free(table->key);
		free(table->value);
		free(table);
		table = tmp;
	}
	*tables = NULL;
}

t_table	*ft_getrow(t_table *table, char *key)
{
	while (table)
	{
		if (!ft_strcmp_str(table->key, key, ft_strlen_str(key, 0) + 1))
			return (table);
		table = table->next;
	}
	return (NULL);
}
