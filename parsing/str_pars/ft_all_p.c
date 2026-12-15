/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_all_p.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:34:36 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:34:37 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static void	ft_free(void **str)
{
	if (*str)
	{
		free(*str);
		*str = 0;
	}
}

static void	ft_free_all(t_all **all)
{
	t_all	*tmp;

	while (*all != 0)
	{
		tmp = *all;
		*all = (*all)->next;
		ft_free(&tmp->str);
		free(tmp);
	}
	*all = 0;
}

static t_all	*ft_last(t_all *all)
{
	t_all	*first;

	first = all;
	while (first->next)
	{
		first = first->next;
	}
	return (first);
}

static void	ft_add_all(t_all **head, t_all *new)
{
	t_all	*last;

	if (!new || !head)
		return ;
	last = *head;
	if (last)
	{
		last = ft_last(*head);
		last->next = new;
	}
	else
		*head = new;
}

int	ft_get_all(void **str, size_t size, int bo)
{
	t_all			*node;
	static t_all	*head;

	if (bo == 0)
	{
		node = malloc(sizeof(t_all));
		if (!node)
			return (0);
		*str = malloc(size);
		if (!*str)
		{
			free(node);
			return (0);
		}
		node->str = *str;
		node->back = NULL;
		node->next = NULL;
		ft_add_all(&head, node);
	}
	else
		ft_free_all(&head);
	return (1);
}
