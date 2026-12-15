/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_setup.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:19 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 19:05:02 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

size_t	ft_cmdlen(t_data *data)
{
	size_t	i;

	i = 0;
	while (data && data->type != 7)
	{
		if ((data->type == 0 || data->type == 1337) && data->content)
			i++;
		data = data->next;
	}
	return (i);
}

static int	ft_get_argv(t_data **data, char ***argv, int *type)
{
	size_t	size;
	size_t	i;

	size = ft_cmdlen(*data);
	*argv = NULL;
	if (size)
	{
		*argv = malloc((size + 1) * sizeof(char *));
		if (!*argv)
			return (0);
	}
	i = 0;
	while ((*data) && (*data)->type != 7)
	{
		if (size && ((*data)->type == 0
				|| (*data)->type == 1337) && (*data)->content)
		{
			*type = (*data)->type;
			(*argv)[i++] = (*data)->content;
		}
		(*data) = (*data)->next;
	}
	if (size)
		(*argv)[i] = NULL;
	return (1);
}

static size_t	ft_charlistlen(char **list)
{
	size_t	i;

	i = 0;
	while (list[i])
		i++;
	return (i);
}

static int	ft_get_path(char *p, char ***path)
{
	if (!p || !p[0])
		p = ".";
	*path = ft_split_str(p, ':', "/");
	if (!*path)
		return (0);
	return (1);
}

int	ft_get_to_pipe(t_command *command, t_data **data, char	*p, char **env)
{
	char	**argv;
	char	*name;
	char	**path;

	command->parethesis = 0;
	if (!ft_get_argv(data, &argv, &command->parethesis))
		return (0);
	if (command->failed == -1)
		(free(argv), argv = NULL);
	if (argv && ft_get_collector()->get_us
		&& !ft_addcopy_to_env("_", argv[ft_charlistlen(argv) - 1], 3))
		return (free(argv), 0);
	path = NULL;
	if (argv && !ft_get_path(p, &path))
		return (free(argv), 0);
	name = NULL;
	if (argv && !ft_checkcmd(argv[0], path, &name, command->parethesis))
		return (ft_free_str(path), free(argv), 0);
	ft_free_str(path);
	ft_set_command_env(command, name, argv, env);
	return (1);
}
