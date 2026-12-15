/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:33 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:33:34 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_echo(char **arv)
{
	size_t	i;
	size_t	j;

	if (!arv[1])
		return (write(1, "\n", 1), 0);
	i = ft_check_flag('n', &arv[1], &arv);
	j = 0;
	while (arv[j] && arv[j + 1])
	{
		ft_printf(1, "%s ", &arv[j]);
		j++;
	}
	ft_printf(1, "%s", &arv[j]);
	if (!i)
		write(1, "\n", 1);
	return (0);
}
