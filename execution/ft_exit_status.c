/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_status.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:31 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/24 21:14:22 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

char	*ft_get_tmp_file_name(void)
{
	char	number[11];
	char	*tmp;
	size_t	i;
	size_t	size;

	i = 0;
	while (i < 2147483647)
	{
		size = ft_nbrlen(i + 1);
		ft_itoa(i + 1, number, size);
		tmp = ft_strjoin_str("/tmp/minishell_heredoc", number, 22, size);
		if (!tmp)
			return (0);
		if (access(tmp, F_OK) == -1)
			return (tmp);
		free(tmp);
		i++;
	}
	return (NULL);
}

static	int	ft_get_exit_status(t_child_process *child,
	int exit_status, int *signaled)
{
	int	status;

	if (child->pid == -3 && exit_status == -1)
		return (exit_status);
	else if (child->pid == -3)
		return (0);
	if (child->pid != -2)
	{
		waitpid(child->pid, &status, 0);
		if (!*signaled && WIFSIGNALED(status) && WTERMSIG(status) != SIGPIPE)
			(write(2, "\n", 1), *signaled = 1,
				exit_status = 128 + WTERMSIG(status));
		else
			exit_status = WEXITSTATUS(status);
	}
	else
		exit_status = 1;
	return (exit_status);
}

int	ft_get_exit(void)
{
	t_child_process	*child;
	int				exit_status;
	int				signaled;

	child = ft_get_collector()->child_processes;
	exit_status = -1;
	g_trigger = -1;
	signaled = 0;
	while (child)
	{
		exit_status = ft_get_exit_status(child, exit_status, &signaled);
		child = child->next;
	}
	ft_clean_collector(2);
	if (exit_status != -1 && !ft_exit_status(exit_status))
		return (0);
	return (1);
}

int	ft_choose_value(int in, int out)
{
	if (out != -1 && in == -1)
		return (-3);
	return (-2);
}

int	ft_exit_status(int status)
{
	char	sts[4];

	ft_itoa(status, sts, ft_nbrlen(status));
	if (!ft_addcopy_to_env("?", sts, 0))
		return (0);
	return (1);
}
