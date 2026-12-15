/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execve_built_in.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:13 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:29:38 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_execute_built_in(char *name, char **argv, char **env, int in_child)
{
	int	rtn;

	rtn = -1;
	if (!name)
		return (0);
	else if (!ft_strcmp_str(name, "echo", 5))
		rtn = ft_echo(argv);
	else if (!ft_strcmp_str(name, "env", 4))
		rtn = ft_env(argv);
	else if (!ft_strcmp_str(name, "pwd", 4))
		rtn = ft_pwd();
	else if (!ft_strcmp_str(name, "exit", 6))
		rtn = ft_exit(name, argv, env, in_child);
	else if (!ft_strcmp_str(name, "cd", 3))
		rtn = ft_cd(argv);
	else if (!ft_strcmp_str(name, "export", 7))
		rtn = ft_export(argv);
	else if (!ft_strcmp_str(name, "unset", 6))
		rtn = ft_unset(argv);
	return (rtn);
}

int	ft_execve_built_in_child(const char *name,
		char *const *argv, char *const *env)
{
	int	rtn;

	(void)env;
	rtn = ft_execute_built_in((char *)name, (char **)argv, (char **)env, 1);
	if (rtn == -1 && name[0] == '(')
		rtn = ft_parenthesis((char *)name);
	if (rtn != -1)
		(free((char *)name), free((char **)argv),
			ft_free_str((char **)env), ft_get_all(NULL, 0, 1),
			ft_get_collector()->delete_hd = 0,
			ft_clean_collector(15),
			ft_destroytable(ft_envirement()),
			rl_clear_history(), exit(rtn));
	return (rtn);
}
