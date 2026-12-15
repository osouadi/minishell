/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:02 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/23 15:27:50 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_env(char **argv)
{
	if (argv[1])
		return (write(2, "minishell: env: too many options\n", 33), 127);
	ft_printenv();
	return (0);
}
