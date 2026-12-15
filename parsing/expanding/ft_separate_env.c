/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_separate_env.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:30:32 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:30:35 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static void	ft_get_end(size_t *first, size_t *i, char *rtn, char c)
{
	size_t	position;

	position = 0;
	*first = *i;
	while (rtn[(*i)] && !ft_space(rtn[(*i)]))
	{
		c = ft_get_qout(rtn[(*i)]);
		if (c != '\0')
		{
			++(*i);
			position = ft_get_position(&rtn[*i], c, *i, rtn);
			while (rtn[(*i)] && position > 0)
			{
				(*i)++;
				position--;
			}
		}
		if (!rtn[(*i)])
			break ;
		(*i)++;
	}
}

int	ft_separate_env(char *rtn, t_data **data, t_others **others, size_t i)
{
	size_t	first;

	first = 0;
	while (rtn[i])
	{
		while (rtn[i] && ft_space(rtn[i]))
			i++;
		if (!ft_space(rtn[i]))
		{
			ft_get_end(&first, &i, rtn, 0);
			if (!rtn[first])
				return (1);
			if (ft_get_str_env(&rtn[first], data, i - first, others) == 0)
				return (0);
			if (!rtn[i])
				return (1);
		}
		i++;
	}
	return (1);
}
