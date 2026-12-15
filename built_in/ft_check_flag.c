/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_flag.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:10 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:52:11 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_check_flag(char flag, char **argv, char ***setargv)
{
	char	*current;
	size_t	i;
	int		rtn;

	i = 0;
	rtn = 0;
	while (argv[i])
	{
		current = argv[i];
		if (*current != '-')
			return (*setargv = &argv[i], rtn);
		current++;
		if (!*current)
			return (*setargv = &argv[i], rtn);
		while (*current && *current == flag)
			current++;
		if (*current)
			return (*setargv = &argv[i], rtn);
		rtn = 1;
		i++;
	}
	return (*setargv = &argv[i], rtn);
}
