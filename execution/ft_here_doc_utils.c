/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_here_doc_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:34 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:17:06 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_free_heredoc(int delete_hd)
{
	t_collector	*c;
	int			*hd_fd;
	char		**hd_tmp;
	size_t		i;

	c = ft_get_collector();
	hd_fd = c->here_doc;
	hd_tmp = c->tmp_files;
	i = 0;
	while (hd_fd[i] != -1)
	{
		ft_close(hd_fd[i]);
		hd_fd[i] = -1;
		if (delete_hd)
			unlink(hd_tmp[i]);
		free(hd_tmp[i]);
		hd_tmp[i] = NULL;
		i++;
	}
}

size_t	ft_get_shortest(char *line)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (i == 0 && ((line[i] >= '0' && line[i] <= '9')
				|| line[i] == '-' || line[i] == '?'
				|| line[i] == '*' || line[i] == '$'))
			return (1);
		if (!((line[i] >= '0' && line[i] <= '9')
				|| (line[i] >= 'A' && line[i] <= 'Z')
				|| (line[i] >= 'a' && line[i] <= 'z')
				|| line[i] == '_'))
			break ;
		i++;
	}
	return (i);
}

static long	ft_expand(t_table *env, int fd, char *line)
{
	size_t	skip;
	char	*tmp;
	char	*msg;

	skip = ft_get_shortest(line);
	if (skip)
	{
		tmp = ft_strdup_str(line, skip);
		if (!tmp)
			return (-1);
		msg = ft_get_value(env, tmp);
		ft_printf(fd, "%s", &msg);
		free(tmp);
	}
	else
		write(fd, "$", 1);
	return (skip);
}

int	ft_write_and_expand(t_table *env, int fd, char *line, int expand)
{
	size_t	i;
	long	skip;

	i = 0;
	while (line[i])
	{
		if (expand && line[i] == '$')
		{
			skip = ft_expand(env, fd, &line[i + 1]);
			if (skip == -1)
				return (0);
			i += skip;
		}
		else
			write(fd, &line[i], 1);
		i++;
	}
	write(fd, "\n", 1);
	return (1);
}

int	ft_remove_quotes(char **limitter)
{
	size_t	size;

	size = ft_strlen_str(*limitter, 0);
	if (!ft_strchr_str(*limitter, size, '"')
		&& !ft_strchr_str(*limitter, size, '\''))
		return (1);
	if (!ft_strdup_str_env(*limitter, size, 0, limitter))
		return (-1);
	return (0);
}
