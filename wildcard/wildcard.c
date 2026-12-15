/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:33 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/08 13:26:24 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wildcard.h"

extern int	g_trigger;

char	*ft_mix(char *s1, char *s2)
{
	char	*tmp;
	char	*result;

	tmp = NULL;
	if (s1)
	{
		tmp = ft_strjoin_str(s1, " ", ft_strlen_str(s1, 0), 1);
		if (!tmp)
			return (NULL);
	}
	result = ft_strjoin_str(tmp, s2,
			ft_strlen_str(tmp, 0), ft_strlen_str(s2, 0));
	free(tmp);
	if (!result)
		return (NULL);
	return (result);
}

static DIR	*ft_opendir(char *path, char **pattern, char **addon)
{
	DIR			*dir;
	char		*n_path;
	struct stat	s;
	size_t		size;

	if (ft_strchr_str(*pattern, ft_strlen_str(*pattern, '*'), '/'))
	{
		size = ft_getlastslash(*pattern, ft_strlen_str(*pattern, '*'));
		n_path = ft_strdup_str(*pattern, size);
		if (!n_path)
			return (NULL);
		if (stat(n_path, &s) == -1)
			return (free(n_path), NULL);
		if ((s.st_mode & S_IFMT) != S_IFDIR)
			return (free(n_path), NULL);
		dir = opendir(n_path);
		*addon = n_path;
		*pattern += size;
		return (dir);
	}
	if (!path)
		return (*addon = path, opendir("."));
	else
		return (*addon = ft_strdup_str(path,
				ft_strlen_str(path, 0)), opendir(path));
}

static int	ft_add_to_result(struct dirent *dir,
		char **result, char *pattern, char *addon)
{
	int		inv;
	char	*ishere;
	char	*name[2];
	int		rtn;

	inv = ft_choose_visibilty(pattern);
	if (!ft_check_for_visibility(dir->d_name, dir->d_type, inv))
		return (1);
	name[0] = ft_strjoin_str(addon, dir->d_name,
			ft_strlen_str(addon, 0), ft_strlen_str(dir->d_name, 0));
	if (!name[0])
		return (free(*result), 0);
	name[1] = ft_get_check_name(name[0]);
	rtn = ft_check_pattern(name, pattern, &ishere, dir->d_type);
	if (rtn != 1)
		return (free(*result), free(name[0]), rtn);
	free(name[0]);
	if (ishere && !ft_treat_if_here(ishere, result))
		return (free(ishere), 0);
	return (free(ishere), 1);
}

int	ft_get_wildcard(char *path, char *pattern, char **result)
{
	DIR				*dptr;
	struct dirent	*dir;
	char			*addon;
	int				rtn;

	addon = NULL;
	dptr = ft_opendir(path, &pattern, &addon);
	if (!dptr || (path && !addon))
		return (free(addon), 1);
	dir = readdir(dptr);
	*result = NULL;
	while (dir)
	{
		rtn = ft_add_to_result(dir, result, pattern, addon);
		if (rtn != 1)
			return (free(addon), closedir(dptr), rtn);
		dir = readdir(dptr);
	}
	free(addon);
	closedir(dptr);
	if (g_trigger == 130)
		return (free(*result), 130);
	return (1);
}
