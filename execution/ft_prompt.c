/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_prompt.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:45 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/20 16:56:48 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

size_t	ft_filelen(char *dir)
{
	size_t	size;

	size = ft_strlen_str(dir, 0);
	if (size != 1)
	{
		if (dir[size - 1] == '/')
		{
			while (size && dir[size - 1] == '/')
				size--;
		}
		while (size && dir[size - 1] != '/')
			size--;
	}
	else
		size = 0;
	return (size);
}

static int	ft_getcwd(char **cwd)
{
	char	*dir;

	dir = ft_get_value(*ft_envirement(), "$PWD");
	if (!dir)
		return (*cwd = "\\W", 1);
	*cwd = dir;
	return (1);
}

static int	ft_setup_pso(char *prompt, size_t *i)
{
	char	*home;
	size_t	dir_size;
	size_t	size;
	char	*dir;

	ft_getcwd(&dir);
	home = ft_get_value(*ft_envirement(), "HOME");
	if (home)
	{
		if (!ft_strcmp_str(dir, home, ft_strlen_str(home, 0) + 1))
			dir = "~";
	}
	dir_size = ft_filelen(dir);
	size = ft_strlen_str(&dir[dir_size], 0);
	ft_strcpy(&prompt[*i], &dir[dir_size], size);
	*i += size;
	return (1);
}

size_t	ft_promptlen(char *data)
{
	size_t	i;
	size_t	size;

	size = 0;
	i = 0;
	while (data[i])
	{
		if (data[i] == '\\' && data[i + 1] == 'W')
		{
			size += 255;
			i++;
		}
		i++;
		size++;
	}
	return (size);
}

int	ft_treat_ps(char *data, char **prompt)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	*prompt = malloc(ft_promptlen(data) + 1);
	if (!*prompt)
		return (0);
	while (data[i])
	{
		if (data[i] == '\\' && data[i + 1] == 'W')
		{
			if (!ft_setup_pso(*prompt, &j))
				return (0);
			i++;
		}
		else
		{
			prompt[0][j] = data[i];
			j++;
		}
		i++;
	}
	prompt[0][j] = 0;
	return (1);
}
