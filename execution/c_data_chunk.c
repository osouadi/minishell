/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_data_chunk.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:02 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/03 14:35:03 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_execute_chunks(void)
{
	long			result;
	t_data_chunk	*chunks;

	chunks = (ft_get_collector())->chunks;
	while (chunks)
	{
		ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &result);
		if (chunks->type == -1
			|| (!chunks->type && result) || (chunks->type && !result))
		{
			result = ft_process_chunc(chunks);
			if (!result)
				return (0);
			if (result == 2)
				return (1);
		}
		chunks = chunks->next;
	}
	return (1);
}

void	ft_destroy_chunks(t_data_chunk **chunks)
{
	t_data_chunk	*tmp;

	while (*chunks)
	{
		tmp = (*chunks)->next;
		free((*chunks));
		(*chunks) = tmp;
	}
}

static t_data_chunk	*ft_init_chunk(t_data *start, t_data *finish, int type)
{
	t_data_chunk	*chunk;

	chunk = malloc(sizeof(t_data_chunk));
	if (!chunk)
		return (NULL);
	chunk->chunk = start;
	finish->next = NULL;
	chunk->next = NULL;
	chunk->type = type;
	return (chunk);
}

int	ft_addchunk(t_data_chunk **chunks, t_data *start, t_data *finish, int type)
{
	t_data_chunk	*chunk;
	t_data_chunk	*tmp;

	chunk = ft_init_chunk(start, finish, type);
	if (!chunk)
		return (0);
	if (!*chunks)
		return (*chunks = chunk, 1);
	tmp = *chunks;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = chunk;
	return (1);
}
