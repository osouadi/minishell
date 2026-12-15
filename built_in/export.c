/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:06 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/23 15:50:41 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

static size_t	ft_get_idetifiersize(char *key)
{
	size_t	i;

	i = 0;
	while (key[i] && key[i] != '+' && key[i] != '=')
	{
		i++;
	}
	if (i == 0)
		i++;
	return (i);
}

static int	ft_check_key(char *key)
{
	size_t	size;
	size_t	i;

	size = ft_get_idetifiersize(key);
	if (key[size] == '+' && key[size + 1] != '=')
		return (ft_print_export_error(key), 0);
	i = 0;
	while (i < size)
	{
		if (i == 0 && (key[i] >= '0' && key[i] <= '9'))
			return (ft_print_export_error(key), 0);
		if (!((key[i] >= '0' && key[i] <= '9')
				|| (key[i] >= 'A' && key[i] <= 'Z') || key[i] == '_'
				|| (key[i] >= 'a' && key[i] <= 'z')))
			return (ft_print_export_error(key), 0);
		i++;
	}
	return (1);
}

static int	ft_export_complete_task(char *row[2], char *key, size_t size)
{
	char	*tmp;
	t_table	*data;

	data = NULL;
	if (key[size] == '+')
		data = ft_getrow(*ft_envirement(), row[0]);
	if (data)
	{
		tmp = row[1];
		row[1] = ft_strjoin_str(data->value, tmp,
				ft_strlen_str(data->value, 0),
				ft_strlen_str(tmp, 0));
		free(tmp);
		if (!row[1])
			return (free(row[0]), 0);
	}
	if (!ft_addcopy_to_env(row[0], row[1], 2))
		return (free(row[0]), free(row[1]), 0);
	return (free(row[0]), free(row[1]), 1);
}

static int	ft_export_variable(char *key)
{
	char	*row[2];
	char	*tmp;
	t_table	*data;
	size_t	size;

	size = ft_get_idetifiersize(key);
	if (!key[size])
	{
		data = ft_getrow(*ft_envirement(), key);
		if (!data && !ft_addcopy_to_env(key, "", 1))
			return (0);
		if (data && data->value[0] && !ft_addcopy_to_env(key, data->value, 2))
			return (0);
		return (1);
	}
	row[0] = ft_strdup_str(key, size);
	if (!row[0])
		return (0);
	tmp = &key[ft_strlen_str(key, '=') + 1];
	row[1] = ft_strdup_str(tmp, ft_strlen_str(tmp, 0));
	if (!row[1])
		return (free(row[0]), 0);
	if (!ft_export_complete_task(row, key, size))
		return (0);
	return (1);
}

int	ft_export(char **argv)
{
	size_t	i;
	int		rtn;

	if (!argv[1])
	{
		ft_printexport();
		return (0);
	}
	i = 1;
	rtn = 0;
	while (argv[i])
	{
		if (ft_check_key(argv[i]))
		{
			if (!ft_export_variable(argv[i]))
				return (2);
		}
		else
			rtn = 1;
		i++;
	}
	return (rtn);
}
