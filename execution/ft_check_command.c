/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_command.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:13 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 15:46:54 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

int	ft_isdir(char *dir)
{
	struct stat	s;

	if (stat(dir, &s) == -1)
		return (0);
	return (S_ISDIR(s.st_mode));
}

static int	ft_is_relative_cmd(char *cmd, char **result, int built)
{
	char	*tmp;

	*result = NULL;
	tmp = ft_strdup_str(cmd, ft_strlen_str(cmd, 0));
	if (!tmp)
		return (0);
	if (built)
		return (*result = tmp, 1);
	if (ft_isdir(cmd))
		return (free(tmp), ft_printf(2,
				"minishell: %s: Is a directory\n", &cmd), g_trigger = 126, 1);
	if (access(tmp, F_OK) == -1)
		return (free(tmp), ft_printf(2,
				"minishell: %s: No such file or directory\n",
				&cmd), g_trigger = 127, 1);
	if (access(tmp, X_OK) == -1)
		return (free(tmp), ft_printf(2,
				"minishell: %s: Permission denied\n", &cmd), g_trigger = 126, 1);
	return (*result = tmp, 1);
}

int	ft_is_built_in(char *cmd)
{
	return (!cmd || !ft_strcmp_str(cmd, "echo", 5)
		|| !ft_strcmp_str(cmd, "cd", 3)
		|| !ft_strcmp_str(cmd, "pwd", 4)
		|| !ft_strcmp_str(cmd, "export", 7)
		|| !ft_strcmp_str(cmd, "unset", 6)
		|| !ft_strcmp_str(cmd, "env", 4)
		|| !ft_strcmp_str(cmd, "exit", 5)
		|| cmd[0] == '(');
}

int	ft_checkcmd(char	*cmd, char **path, char **result, int type)
{
	int		i;
	char	*tmp;

	i = (type == 1337
			|| (ft_is_built_in(cmd) && (!cmd || cmd[0] != '(')));
	if (ft_strchr_str(cmd, ft_strlen_str(cmd, 0), '/') || i)
	{
		if (!ft_is_relative_cmd(cmd, result, i))
			return (0);
		return (1);
	}
	i = 0;
	while (path && path[i])
	{
		tmp = ft_strjoin_str(path[i], cmd,
				ft_strlen_str(path[i], 0), ft_strlen_str(cmd, 0));
		if (!tmp)
			return (0);
		if (!ft_isdir(tmp) && access(tmp, X_OK) == 0)
			return (*result = tmp, 1);
		free(tmp);
		i++;
	}
	return (*result = NULL, ft_printf(2,
			"minishell: %s: command not found\n", &cmd), g_trigger = 127, 1);
}
