/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_list_back.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:35:04 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:35:06 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

t_data	*ft_get_last(t_data *data)
{
	if (!data)
		return (0);
	while (data)
	{
		if (!data->next)
			break ;
		data = data->next;
	}
	return (data);
}

void	ft_add_list_back(t_data **head, t_data *newnode)
{
	t_data	*last;

	if (!newnode || !head)
		return ;
	last = *head;
	if (last)
	{
		last = ft_get_last(*head);
		last->next = newnode;
	}
	else
		*head = newnode;
}
