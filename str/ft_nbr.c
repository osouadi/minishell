/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_nbr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:52 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/26 16:12:26 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_str.h"

void	ft_close(int fd)
{
	if (fd >= 0)
		close(fd);
}

int	ft_pow(int nbr, int power)
{
	int	result;

	result = nbr;
	nbr = 1;
	while (power)
	{
		nbr *= result;
		power--;
	}
	return (nbr);
}

size_t	ft_nbrlen(int nbr)
{
	size_t	i;

	if (nbr == 0)
		return (1);
	i = 0;
	if (nbr < 0)
		i++;
	while (nbr)
	{
		nbr /= 10;
		i++;
	}
	return (i);
}

void	ft_itoa(int nbr, char *result, size_t size)
{
	size_t	i;
	int		module;
	int		sign;

	i = 0;
	sign = 1;
	if (nbr < 0)
	{
		result[0] = '-';
		i++;
		sign = -1;
	}
	module = ft_pow(10, size - i - 1);
	while (i < size)
	{
		result[i] = nbr / module * sign + '0';
		nbr %= module;
		module /= 10;
		i++;
	}
	result[i] = 0;
}
