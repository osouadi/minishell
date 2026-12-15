/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 12:59:38 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/23 15:52:31 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_change_dir(char *ndir)
{
	size_t	size;
	int		rtn;

	if (!ndir[0])
		ndir = ".";
	if (ft_strcmp_str(ndir, "..", 2))
		return (chdir(ndir));
	size = 2;
	while (ndir[size] == '/')
		size++;
	if (ndir[size] || !access(ndir, X_OK))
		return (chdir(ndir));
	ndir = ft_get_value(*ft_envirement(), "$PWD");
	size = ft_strlen_str(ndir, 0);
	while (ndir[size] != '/')
		size--;
	ndir = ft_strdup_str(ndir, size);
	if (!ndir)
		return (-1);
	rtn = chdir(ndir);
	free(ndir);
	return (rtn);
}

void	ft_print_cd_error(char *ndir)
{
	char	*buffer;

	buffer = ft_strjoin_str("minishell: cd: ",
			ndir, 15, ft_strlen_str(ndir, 0));
	if (!buffer)
		return (perror("minishell"));
	perror(buffer);
	free(buffer);
}

void	ft_print_export_error(char *key)
{
	char	*buffer;
	char	*tmp;

	tmp = ft_strjoin_str("minishell: export: `",
			key, 20, ft_strlen_str(key, 0));
	if (!tmp)
		return ;
	buffer = ft_strjoin_str(tmp, "': not a valid identifier\n",
			ft_strlen_str(tmp, 0), 26);
	free(tmp);
	if (!buffer)
		return ;
	write(2, buffer, ft_strlen_str(buffer, 0));
	free(buffer);
}
