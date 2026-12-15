/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envirement_print.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:38 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:48:39 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

void	ft_printenv(void)
{
	t_table	*env;
	char	*args[2];

	env = *ft_envirement();
	while (env)
	{
		args[0] = env->key;
		args[1] = env->value;
		if (env->visibility >= 2)
			ft_printf(1, "%s=%s\n", args);
		env = env->next;
	}
}

void	ft_printexport(void)
{
	t_table	*env;
	char	*args[2];

	env = *ft_envirement();
	while (env)
	{
		args[0] = env->key;
		args[1] = env->value;
		if (env->visibility == 2)
			ft_printf(1, "declare -x %s=\"%s\"\n", args);
		else if (env->visibility == 1)
			ft_printf(1, "declare -x %s\n", args);
		env = env->next;
	}
}
