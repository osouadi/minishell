/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:47 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:29:11 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_trigger;

static int	ft_routine(void)
{
	char		*str;
	char		*prompt;
	char		*ps1;

	prompt = NULL;
	ps1 = ft_get_value(*ft_envirement(), "PS1");
	if (ps1 && !ft_treat_ps(ps1, &prompt))
		return (0);
	g_trigger = -2;
	str = readline(prompt);
	g_trigger = 0;
	free(prompt);
	if (!ft_treat_prompt(str))
		return (0);
	return (1);
}

static int	ft_check_tty(void)
{
	if (!isatty(0) || !isatty(1))
		return (write(2,
				"minishell: can't detect a tty in stdin or stdout\n", 49), 0);
	return (1);
}

int	main(int argc, char *argv[], char *arge[])
{
	int			result;
	long		rtn;

	(void)argc;
	if (!ft_check_tty())
		return (2);
	rtn = 0;
	rl_catch_signals = 0;
	if (!ft_signal_event(SIGINT, ft_main_handler)
		|| !ft_signal_event(SIGQUIT, ft_main_handler))
		return (0);
	g_trigger = 0;
	if (!ft_get_envirement(arge) || !ft_adddefault(ft_envirement(), argv[0]))
		return (ft_destroytable(ft_envirement()), 1);
	while (1)
	{
		result = ft_routine();
		if (result <= 0)
			break ;
		ft_get_all(NULL, 0, 1);
	}
	return (rl_clear_history(), ft_stol_ptr(ft_get_value(*ft_envirement(), "?"),
			&rtn), ft_get_all(NULL, 0, 1),
		ft_destroytable(ft_envirement()), ft_clean_collector(15),
		(unsigned char)rtn);
}
