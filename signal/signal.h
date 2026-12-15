/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 10:02:36 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/13 10:02:37 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNAL_H
# define SIGNAL_H

# include <signal.h>
# include "../execution/execution.h"

int		ft_signal_event(int signal, void (*handler) (int));
void	ft_main_handler(int sig);
void	ft_parenthesis_handler(int sig);

#endif