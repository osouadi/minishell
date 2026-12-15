/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils_a.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:05 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/24 16:13:04 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_convert_to_chunks(t_data *data, t_data_chunk **chunks)
{
	t_data			*start;
	t_data			*end;
	int				type;

	type = -1;
	start = data;
	while (data->next)
	{
		if (data->next && ((data->next)->type == 8 || (data->next)->type == 10))
		{
			end = data;
			data = data->next;
			if (!ft_addchunk(chunks, start, end, type))
				return (0);
			start = data->next;
			type = data->type - 8;
		}
		data = data->next;
	}
	end = data;
	data = data->next;
	if (!ft_addchunk(chunks, start, end, type))
		return (0);
	return (1);
}
