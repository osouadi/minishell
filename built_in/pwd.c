/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:32:21 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/20 16:51:22 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_pwd(void)
{
	char	*result;

	result = ft_get_value(*ft_envirement(), "$PWD");
	if (!result)
		return (ft_printf(2, "pwd: error retrieving current directory:\
 getcwd: cannot access parent directories: No such file \
 or directory\n", NULL), 1);
	ft_printf(1, "%s\n", &result);
	return (0);
}
