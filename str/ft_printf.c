/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:54 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:49:55 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_str.h"

void	ft_printnbr(int fd, long nbr)
{
	if (nbr > 9)
		ft_printnbr(fd, nbr / 10);
	nbr = nbr % 10;
	nbr += '0';
	write(fd, &nbr, 1);
}

void	ft_printf(int fd, char *str, char **args)
{
	size_t	i;

	i = 0;
	while (*str)
	{
		if (*str == '%' && *(str + 1) == 's')
		{
			str++;
			write (fd, args[i], ft_strlen_str(args[i], 0));
			i++;
		}
		else
			write(fd, str, 1);
		str++;
	}
}
