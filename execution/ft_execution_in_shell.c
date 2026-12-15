/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_in_shell.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:25 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/22 16:33:11 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_dupio(int io[2])
{
	io[0] = dup(0);
	if (io[0] == -1)
		return (0);
	io[1] = dup(1);
	if (io[1] == -1)
		return (ft_close(io[0]), 0);
	return (1);
}

static int	ft_get_backup(int og_io[2])
{
	og_io[0] = dup(0);
	if (og_io[0] == -1)
		return (0);
	og_io[1] = dup(1);
	if (og_io[1] == -1)
		return (ft_close(og_io[0]), 0);
	return (1);
}

static void	ft_reset_io(int og_io[2])
{
	if (og_io[0] >= 0)
		dup2(og_io[0], 0);
	ft_close(og_io[0]);
	og_io[0] = -2;
	if (og_io[1] >= 0)
		dup2(og_io[1], 1);
	ft_close(og_io[1]);
	og_io[1] = -2;
}

int	ft_execute_in_shell(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;
	int			exit_status;

	command.failed = 1;
	if (!ft_openio(integers[0], *data))
		return (0);
	if (!ft_get_to_pipe(&command, data,
			ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	ft_set_command_io(&command, integers[0][0], integers[0][1], -1);
	if (!ft_get_backup(integers[1]))
		return (0);
	if (!ft_redirect(integers[0][0], 0) || !ft_redirect(integers[0][1], 1))
		return (ft_close(integers[0][0]), ft_close(integers[0][1]), 0);
	exit_status = 1;
	if (!ft_strcmp_str(command.name, "exit", 5))
		ft_reset_io(integers[1]);
	if (integers[0][0] != -1 && integers[0][1] != -1)
		exit_status = ft_execute_built_in(command.name,
				command.argv, command.env, 0);
	(free(command.name), free(command.argv), ft_reset_io(integers[1]));
	if (exit_status == -1 || !ft_exit_status(exit_status))
		return (0);
	return (1);
}
