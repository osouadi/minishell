/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_shell_level.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:53 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/26 18:17:33 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envirement.h"

int	ft_isnbr(char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		str++;
	}
	return (1);
}

int	ft_stol_ptr(char *str, long *nbr)
{
	unsigned long	t;
	int				s;

	t = 0;
	s = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			s = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		if (t > (9223372036854775807UL + 48UL - *str) / 10
			|| ((s == -1 && t > 9223372036854775808UL + 48UL - *str) / 10))
			return (0);
		t = t * 10 + *str - '0';
		str++;
	}
	return (*nbr = (long)t * s, 1);
}

static void	ft_bzero(char *str, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		str[i] = 0;
		i++;
	}
}

int	ft_update_shell_lvl(t_table **env)
{
	t_table	*slv;
	char	value[4];
	long	nbr;

	ft_bzero(value, 4);
	slv = ft_getrow(*env, "SHLVL");
	if (!slv || !ft_isnbr(slv->value) || !ft_stol_ptr(slv->value, &nbr))
		value[0] = '1';
	else if (!value[0])
	{
		if (nbr < 0 || nbr >= 2147483647)
			value[0] = '0';
		else if (nbr >= 999 && nbr < 2147483647)
		{
			value[0] = '1';
			(write(2, "minishell: warning: shell level (", 33),
				ft_printnbr(2, nbr + 1),
				write(2, ") too high, resetting to 1\n", 27));
		}
		else
			ft_itoa(nbr + 1, value, ft_nbrlen(nbr + 1));
	}
	if (!ft_addcopy_to_env("SHLVL", value, 2))
		return (0);
	return (1);
}
