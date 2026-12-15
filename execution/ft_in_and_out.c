/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_in_and_out.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:39 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/23 12:50:25 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	ft_open(char *file, int flag, int permition, int check)
{
	int	fd;
	int	is_dir;
	int	to_create;

	is_dir = 0;
	to_create = 0;
	if (check != R_OK && ft_isdir(file))
		return (ft_printf(2, "minishell: %s: Is a directory\n", &file), -1);
	else if (check == R_OK && ft_isdir(file))
		is_dir = 1;
	if (check != W_OK && !is_dir && access(file, F_OK) == -1)
		return (ft_printf(2,
				"minishell: %s: No such file or directory\n", &file), -1);
	else if (check == W_OK && access(file, F_OK) == -1)
		to_create = 1;
	if (!to_create && access(file, check) == -1)
		return (ft_printf(2, "minishell: %s: Permission denied\n", &file), -1);
	fd = open(file, flag, permition);
	if (fd == -1 && check == W_OK && file[0])
		return (ft_printf(2,
				"minishell: %s: Text file busy\n", &file), -1);
	else if (fd == -1 && check == W_OK)
		return (ft_printf(2,
				"minishell: %s: No such file or directory\n", &file), -1);
	return (fd);
}

static int	ft_openin(char *file, int isdoc, int *in, int hd)
{
	int		fd;

	ft_close(*in);
	if (!file)
		return (*in = -1, 1);
	if (isdoc)
		fd = hd;
	else
		fd = ft_open(file, O_RDONLY, 0, R_OK);
	return (*in = fd, 1);
}

static int	ft_openout(char *file, int isappend, int *out)
{
	ft_close(*out);
	if (!file)
		return (*out = -1, 1);
	if (isappend)
		*out = ft_open(file, O_WRONLY | O_CREAT | O_APPEND,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, W_OK);
	else
		*out = ft_open(file, O_WRONLY | O_CREAT | O_TRUNC,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, W_OK);
	return (1);
}

static int	ft_processing_io(t_data *data, int io[2], t_collector *c, size_t *i)
{
	int			res;

	res = 1;
	if (data->type == 4)
	{
		res = ft_openin(data->content,
				data->type - 3, &io[0], (c->here_doc)[*i]);
		(c->here_doc)[*i] = -2;
		(*i)++;
	}
	else if (data->type == 3)
		res = ft_openin(data->content, data->type - 3, &io[0], -1);
	else if (data->type == 5 || data->type == 6)
		res = ft_openout(data->content, data->type - 5, &io[1]);
	if (!res)
		return (0);
	if (io[0] == -1 || io[1] == -1)
		return (2);
	return (1);
}

int	ft_openio(int io[2], t_data *data)
{
	int			res;
	t_collector	*c;
	size_t		i;

	res = 1;
	c = ft_get_collector();
	i = 0;
	while ((c->here_doc)[i] == -2)
		i++;
	while (data && data->type != 7)
	{
		res = ft_processing_io(data, io, c, &i);
		if (!res)
			return (0);
		if (res == 2)
			return (1);
		data = data->next;
	}
	return (1);
}
