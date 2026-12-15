/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 09:56:29 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/24 16:33:23 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signal.h"

extern int	g_trigger;

void	ft_main_handler(int sig)
{
	if (sig == SIGQUIT)
		return ;
	if (g_trigger == -2)
	{
		rl_replace_line("", 0);
		write(2, "^C\n", 3);
		rl_on_new_line();
		rl_redisplay();
		if (!ft_addcopy_to_env("?", "130", 0))
			exit(2);
	}
	else if (g_trigger == -3)
	{
		g_trigger = 130;
		write(2, "\n", 1);
		rl_on_new_line();
		ft_close(0);
	}
	else if (g_trigger == -4)
		(write(2, "\n", 1), g_trigger = 130);
}

void	ft_parenthesis_handler(int sig)
{
	if (sig == SIGQUIT)
		return ;
	else if (g_trigger == -3)
	{
		g_trigger = 130;
		write(2, "\n", 1);
		rl_on_new_line();
		ft_close(0);
	}
	else if (g_trigger == -4)
		g_trigger = 130;
}

int	ft_signal_event(int signal, void (*handler) (int))
{
	static struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (sigaction(signal, &sa, NULL) == -1)
		return (0);
	return (1);
}
