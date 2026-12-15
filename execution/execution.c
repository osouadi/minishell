/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:08 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:26:07 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

static int	ft_has_pipe(t_data *data)
{
	while (data)
	{
		if (data->type == 7)
			return (1);
		data = data->next;
	}
	return (0);
}

static int	ft_execute_chunk(t_data_chunk *chunk, char *envc[],
		int (*executer)(t_data **, int [2][2], char *[]), int is_child)
{
	t_data		*data;
	int			integers[2][2];
	int			res;

	data = chunk->chunk;
	ft_init_fd(integers[0]);
	ft_init_fd(integers[1]);
	while (data)
	{
		res = executer(&data, integers, envc);
		if (res == -1)
			res = ft_addcopy_to_env("?", "1", 0);
		if (!res)
			return (0);
	}
	ft_clean_collector(4);
	if (is_child)
	{
		if (!ft_get_exit())
			return (0);
	}
	return (1);
}

static int	ft_add_parsing(t_data_chunk *chunc)
{
	t_data	*data;
	t_data	*befor;
	t_data	*after;
	int		rtn;

	if (!ft_get_new_data(&chunc->chunk))
		return (0);
	data = chunc->chunk;
	befor = NULL;
	while (data)
	{
		after = data->next;
		if (data->content && data->type != 4 && (data->content)[0] != '(')
		{
			g_trigger = -4;
			rtn = ft_apply_parsing(data, &befor, after, &chunc->chunk);
			if (rtn != 1)
				return (rtn);
		}
		else
			befor = data;
		data = data->next;
	}
	return (1);
}

static int	ft_execute_program(t_data_chunk *chunks, char **arge)
{
	int	result;

	if (ft_choose_method(chunks->chunk))
		result = ft_execute_chunk(chunks, arge, ft_execute_in_shell, 0);
	else
		result = ft_execute_chunk(chunks, arge, ft_execute_in_chp, 1);
	return (result);
}

int	ft_process_chunc(t_data_chunk *chunks)
{
	char	**arge;
	long	result;

	ft_rotate_fd();
	result = ft_open_herdocs(chunks->chunk);
	ft_rotate_fd();
	if (!result)
		return (0);
	if (result == 2)
		return (ft_addcopy_to_env("?", "130", 0) * 2);
	result = ft_add_parsing(chunks);
	if (!result)
		return (0);
	if (result == 130)
		return (ft_addcopy_to_env("?", "130", 0) * 2);
	arge = ft_get_argenv(*ft_envirement());
	if (!arge)
		return (0);
	ft_get_collector()->get_us = !ft_has_pipe(chunks->chunk);
	result = ft_execute_program(chunks, arge);
	if (!result)
		return (ft_free_str(arge), 0);
	if (g_trigger > 128)
		return (ft_free_str(arge), 2);
	return (ft_free_str(arge), 1);
}
