/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envirement.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:46 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/14 15:11:15 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

t_table	**ft_envirement(void)
{
	static t_table	*env;

	return (&env);
}

static int	ft_getcurrentdir(void)
{
	char	*dir;

	dir = getcwd(NULL, 0);
	if (!dir)
		return (ft_printf(2, "shell-init: error retrieving \
current directory: getcwd: cannot access parent directories\
: No such file or directory\n", NULL), 1);
	if (!ft_addcopy_to_env("PWD", dir, 2))
		return (free(dir), 0);
	if (!ft_addcopy_to_env("$PWD", dir, 0))
		return (free(dir), 0);
	return (free(dir), 1);
}

int	ft_adddefault(t_table **env, char *name)
{
	t_table	*tmp;

	if (!ft_addcopy_to_env("_", name, 3))
		return (0);
	if (!ft_addcopy_to_env("?", "0", 0))
		return (0);
	tmp = ft_getrow(*env, "PATH");
	if (!tmp && !ft_addcopy_to_env("PATH",
			"/usr/local/bin:/usr/local/sbin:\
/usr/bin:/usr/sbin:/bin:/sbin:.", 0))
		return (0);
	if (!ft_update_shell_lvl(env))
		return (0);
	if (!ft_getcurrentdir())
		return (0);
	tmp = ft_getrow(*env, "OLDPWD");
	if (!tmp && !ft_addcopy_to_env("OLDPWD", "", 1))
		return (0);
	if (!ft_addcopy_to_env("PS1", "\001\x1b[32m\002➜\
 \001\x1b[36;1m\002\\W\001\x1b[33m\002✗\001\x1b[0m\002 ", 0))
		return (0);
	return (1);
}
