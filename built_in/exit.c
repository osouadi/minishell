/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:35:49 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/26 20:29:23 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_exit(char *name, char **argv, char **env, int in_child)
{
	long			i;

	if (!in_child)
		(ft_printf(2, "exit\n", NULL), ft_get_collector()->delete_hd = 0);
	if (!argv[1])
		(free(name), free(argv), ft_free_str(env), ft_get_all(NULL, 0, 1),
			rl_clear_history(),
			ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &i),
			ft_destroytable(ft_envirement()),
			ft_clean_collector(15), exit((unsigned char)i));
	if (!ft_isnbr(argv[1]) || !ft_stol_ptr(argv[1], &i))
		(ft_printf(2,
				"minishell: exit: %s: numeric argument required\n", &argv[1]),
			free(name), free(argv), ft_free_str(env),
			ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()),
			rl_clear_history(), ft_clean_collector(15), exit(2));
	if (argv[2])
		return (ft_printf(2, "minishell: exit: too many arguments\n", NULL), 1);
	(free(name), free(argv), ft_free_str(env), ft_get_all(NULL, 0, 1),
		ft_destroytable(ft_envirement()),
		ft_clean_collector(15), rl_clear_history());
	return (exit((unsigned char)i), 1);
}
