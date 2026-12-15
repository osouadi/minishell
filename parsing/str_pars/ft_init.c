/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:06 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:33:08 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

void	get_start_value(int *i, int *type)
{
	*i = 0;
	*type = -1;
}

void	ft_re_init(t_init **init)
{
	(*init)->end = 0;
	(*init)->i = 0;
	(*init)->first = 0;
	(*init)->string = 0;
	(*init)->c = 0;
	(*init)->boo = 0;
}

int	ft_init(t_others **others, t_table **item)
{
	t_init	*init;

	init = 0;
	if (!ft_get_all((void **)&init, sizeof(t_init), 0))
		return (0);
	ft_re_init(&init);
	(*others)->c = 0;
	(*others)->first = 0;
	(*others)->str = 0;
	(*others)->i = 0;
	(*others)->string = 0;
	(*others)->position = 0;
	(*others)->type = 0;
	(*others)->item = *item;
	(*others)->init = init;
	(*others)->hd = 0;
	(*others)->old = 0;
	return (1);
}
