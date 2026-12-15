/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:35:33 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/23 15:19:40 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

static int	ft_setoldpwd(t_table *pwd)
{
	t_table	*oldpwd;
	char	*pwd_str;
	int		visibility;

	pwd_str = "";
	if (pwd)
		pwd_str = pwd->value;
	oldpwd = ft_getrow(*ft_envirement(), "OLDPWD");
	visibility = 2;
	if (oldpwd && !pwd_str[0])
		visibility = oldpwd->visibility;
	if (visibility != 1 && !ft_addcopy_to_env("OLDPWD", pwd_str, visibility))
		return (0);
	return (1);
}

static char	*ft_get_from_hidden_pwd(char *ndir)
{
	char	*pwd;
	char	*pwd_stash;
	char	*tmp;
	size_t	size;

	pwd_stash = ft_get_value(*ft_envirement(), "$PWD");
	if (!pwd_stash)
		pwd = ft_strdup_str(ndir, ft_strlen_str(ndir, 0));
	else
	{
		size = ft_strlen_str(pwd_stash, 0);
		if (pwd_stash[size - 1] == '/')
		{
			tmp = ft_strdup_str(pwd_stash, size);
			size--;
		}
		else
			tmp = ft_strjoin_str(pwd_stash, "/", size, 1);
		if (!tmp)
			return (NULL);
		pwd = ft_strjoin_str(tmp, ndir, size + 1, ft_strlen_str(ndir, 0));
		free(tmp);
	}
	return (pwd);
}

static int	ft_setup_directory(char *ndir, t_table *tmp)
{
	char	*pwd;

	pwd = getcwd(NULL, 0);
	if (!pwd)
		(write(2, "cd: error retrieving current directory: getcwd: \
cannot access parent directories: No such file or directory\n", 108),
			pwd = ft_get_from_hidden_pwd(ndir));
	if (!pwd)
		return (0);
	if (!ft_addcopy_to_env("$PWD", pwd, 0))
		return (free(pwd), 0);
	if (!tmp && !ft_addcopy_to_env("PWD", pwd, 0))
		return (free(pwd), 0);
	else if (tmp && !ft_addcopy_to_env("PWD", pwd, tmp->visibility))
		return (free(pwd), 0);
	return (free(pwd), 1);
}

static int	ft_get_return(char *ndir, char *arv)
{
	t_table	*tmp;
	int		dir;
	int		print;

	print = 0;
	dir = ft_change_dir(ndir);
	if (arv && !ft_strcmp_str(arv, "-", 2))
		print = 1;
	if (dir == -1)
		return (ft_print_cd_error(ndir), 0);
	if (print)
		ft_printf(1, "%s\n", &ndir);
	tmp = ft_getrow(*ft_envirement(), "PWD");
	if (!ft_setoldpwd(tmp))
		return (0);
	if (!ft_setup_directory(ndir, tmp))
		return (0);
	return (1);
}

int	ft_cd(char **arv)
{
	char	*ndir;

	if (!arv[1])
	{
		ndir = ft_get_value(*ft_envirement(), "HOME");
		if (!ndir)
			return (write(2, "minishell: cd: HOME not set\n", 28), 1);
	}
	else if (arv[2])
		return (write(2, "minishell: cd: too many arguments\n", 34), 1);
	else if (!ft_strcmp_str(arv[1], "-", 2))
	{
		ndir = ft_get_value(*ft_envirement(), "OLDPWD");
		if (!ndir)
			return (write(2, "minishell: cd: OLDPWD not set\n", 30), 1);
	}
	else
		ndir = arv[1];
	if (ft_get_return(ndir, arv[1]))
		return (0);
	return (1);
}
