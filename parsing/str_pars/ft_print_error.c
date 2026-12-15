/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:32:32 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:32:34 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static void	ft_print(char *str)
{
	int	i;

	i = 0;
	write(1, "`", 1);
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
	write(1, "'\n", 2);
}

static int	ft_get_num(char c)
{
	char	*str;
	int		i;

	i = 0;
	str = "><|& ";
	while (str[i])
	{
		if (str[i] == c)
			return (i + 1);
		i++;
	}
	return (0);
}

static int	ft_get_error(char *str)
{
	int	i;
	int	n;

	i = 0;
	n = 2;
	write(2, "`", 1);
	while (str[i] && n > 0)
	{
		if (i == n || str[i] != str[0])
		{
			while (str[i] && ft_get_num(str[i]) && n-- > 0)
			{
				while (str[i] && ft_space(str[i]))
					i++;
				write(2, &str[i], 1);
				if (ft_space(str[i]))
					break ;
			}
			break ;
		}
		i++;
	}
	if (n == 2)
		write(2, "newline", 7);
	return (write(2, "'\n", 2), 1);
}

int	ft_print_errors(char *str, int nbrerr)
{
	write(2, "minishell: ", 11);
	if (nbrerr == 1)
		write(2, "syntax error near unexpected token ", 35);
	if (ft_get_token(str, 0, 0, 0))
		ft_get_error(str);
	else
		ft_print(str);
	return (1);
}
