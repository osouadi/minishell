/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_in_child_process.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:22 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:10:13 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

static int	ft_execute_cmd(t_command command,
		int (*exec)(const char *, char *const *, char *const *))
{
	(ft_close(command.to_close), ft_get_collector()->delete_hd = 0,
		ft_clean_collector(4));
	if (command.parethesis == 1337 && !ft_init_in_and_out())
		return (ft_close(command.in), ft_close(command.out),
			ft_get_all(NULL, 0, 1), ft_clean_collector(3),
			ft_destroytable(ft_envirement()),
			ft_clean_command(command), 1);
	if (!ft_redirect(command.in, 0) || !ft_redirect(command.out, 1))
		return (ft_close(command.in), ft_close(command.out),
			ft_get_all(NULL, 0, 1), ft_clean_collector(11),
			ft_destroytable(ft_envirement()),
			ft_clean_command(command), 1);
	if (!command.argv)
		return (ft_get_all(NULL, 0, 1), ft_clean_collector(11),
			ft_destroytable(ft_envirement()), ft_clean_command(command), 0);
	if (!command.name)
		return (ft_get_all(NULL, 0, 1), ft_clean_collector(11),
			ft_destroytable(ft_envirement()),
			ft_clean_command(command), g_trigger);
	if (exec(command.name, command.argv, command.env) == -1)
		return (ft_get_all(NULL, 0, 1), ft_clean_collector(11),
			ft_destroytable(ft_envirement()),
			ft_clean_command(command), g_trigger);
	return (1);
}

static int	ft_execute_in_child(t_command command)
{
	int	pid;
	int	status;
	int	(*exec)(const char *,
			char *const *, char *const *);

	pid = ft_choose_value(command.in, command.out);
	if (command.in != -1 && command.out != -1)
		pid = fork();
	if (pid == -1)
		return (ft_close(command.in), ft_close(command.out),
			free(command.name), free(command.argv),
			ft_addcopy_to_env("?", "2", 0), 0);
	if (pid == 0)
	{
		exec = execve;
		if (command.is_built_in)
			exec = ft_execve_built_in_child;
		status = ft_execute_cmd(command, exec);
		exit(status);
	}
	(ft_close(command.in), ft_close(command.out),
		free(command.name), free(command.argv));
	if (!ft_add_new_child(&ft_get_collector()->child_processes, pid))
		return (0);
	return (1);
}

static void	ft_pipe_check(int *current_fd, int *pipe_fd)
{
	if (*current_fd == -2 && *pipe_fd != -2)
		*current_fd = *pipe_fd;
	else
		ft_close(*pipe_fd);
}

int	ft_execute_in_chp(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;

	command.failed = 1;
	if (!ft_openio(integers[0], *data))
		return (0);
	if (integers[0][0] == -1 || integers[0][1] == -1)
		command.failed = -1;
	if (!ft_get_to_pipe(&command, data,
			ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	if ((*data) && (*data)->type == 7)
	{
		if (pipe(integers[1]) == -1)
			return (0);
		(*data) = (*data)->next;
	}
	ft_pipe_check(&integers[0][1], &integers[1][1]);
	ft_set_command_io(&command, integers[0][0], integers[0][1], integers[1][0]);
	if (!ft_execute_in_child(command))
		return (0);
	if (integers[1][0] != -2)
		integers[0][0] = integers[1][0];
	return (ft_init_fd(integers[1]), integers[0][1] = -2, command.failed);
}

int	ft_choose_method(t_data *data)
{
	char	*first;

	first = NULL;
	while (data)
	{
		if (data->type == 7)
			return (0);
		else if (!first && (data->type == 0 || data->type == 1337)
			&& (!ft_is_built_in(data->content)
				|| (data->content && (data->content)[0] == '(')))
			return (0);
		else if (!first && data->type == 0)
			first = data->content;
		data = data->next;
	}
	if (!first)
		return (0);
	return (1);
}
