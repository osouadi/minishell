/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_child_list.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:16 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:11:37 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_destroychildren(t_child_process **children)
{
	t_child_process	*child;

	while (*children)
	{
		child = (*children)->next;
		free(*children);
		(*children) = child;
	}
}

static t_child_process	*ft_add_child(int pid)
{
	t_child_process	*child;

	child = malloc(sizeof(t_child_process));
	if (!child)
		return (0);
	child->pid = pid;
	child->next = NULL;
	return (child);
}

int	ft_add_new_child(t_child_process **children, int pid)
{
	t_child_process	*child;
	t_child_process	*last;

	child = ft_add_child(pid);
	if (!child)
		return (0);
	if (!*children)
		return (*children = child, 1);
	last = *children;
	while (last->next)
		last = last->next;
	return (last->next = child, 1);
}
