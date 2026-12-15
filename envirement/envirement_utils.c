/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envirement_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:42 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:55:14 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

static size_t	ft_envlen(void)
{
	t_table	*env;
	size_t	i;

	i = 0;
	env = *ft_envirement();
	while (env)
	{
		if (env->visibility == 2 || env->visibility == 3)
			i++;
		env = env->next;
	}
	return (i);
}

static int	ft_get_key_and_value(char *str, char *row[2])
{
	size_t	s1;

	s1 = ft_strlen_str(str, '=');
	row[0] = ft_strdup_str(str, s1);
	if (!row[0])
		return (0);
	row[1] = ft_strdup_str(str + s1 + 1, ft_strlen_str(str + s1 + 1, 0));
	if (!row[1])
		return (free(row[0]), 0);
	return (1);
}

int	ft_get_envirement(char *v[])
{
	char	*row[2];
	t_table	*env;
	size_t	i;
	t_table	**envirement;

	env = NULL;
	i = 0;
	while (v[i])
	{
		if (!ft_get_key_and_value(v[i], row))
			return (ft_destroytable(&env), 0);
		if (!ft_addrow(&env, row[0], row[1], 2))
			return (free(row[0]), free(row[1]), ft_destroytable(&env), 0);
		i++;
	}
	envirement = ft_envirement();
	*envirement = env;
	return (1);
}

int	ft_addcopy_to_env(char *key, char *value, int visbility)
{
	t_table	*exist;
	char	*new_key;
	char	*new_value;
	t_table	**table;

	table = ft_envirement();
	exist = ft_getrow(*table, key);
	if (exist)
	{
		if (!ft_strcmp_str(exist->value, value, ft_strlen_str(value, 0) + 1))
			return (exist->visibility = visbility, 1);
		new_key = exist->key;
	}
	else
		new_key = ft_strdup_str(key, ft_strlen_str(key, 0));
	if (!exist && !new_key)
		return (0);
	new_value = ft_strdup_str(value, ft_strlen_str(value, 0));
	if (!new_value)
		return (exist->key = NULL, free(new_key), 0);
	if (!ft_addrow(table, new_key, new_value, visbility))
		return (exist->key = NULL, free(new_key), free(new_value), 0);
	return (1);
}

char	**ft_get_argenv(t_table *env)
{
	char	**argenv;
	size_t	i;
	char	*tmp;

	argenv = malloc((ft_envlen() + 1) * sizeof(char *));
	i = 0;
	while (argenv && env)
	{
		if (env->visibility == 2 || env->visibility == 3)
		{
			argenv[i + 1] = NULL;
			tmp = ft_strjoin_str(env->key, "=", ft_strlen_str(env->key, 0), 1);
			if (!tmp)
				return (argenv[i] = NULL, ft_free_str(argenv), NULL);
			argenv[i] = ft_strjoin_str(tmp, env->value, ft_strlen_str(tmp, 0),
					ft_strlen_str(env->value, 0));
			free(tmp);
			if (!argenv[i])
				return (ft_free_str(argenv), NULL);
			i++;
		}
		env = env->next;
	}
	return (argenv[i] = NULL, argenv);
}
