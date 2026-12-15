/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:35:18 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/23 15:49:46 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILT_IN_H
# define BUILT_IN_H

# include "../execution/execution.h"
# include "../signal/signal.h"

int		ft_check_flag(char flag, char **argv, char ***setargv);
int		ft_env(char **argv);
int		ft_echo(char **arv);
int		ft_pwd(void);
int		ft_exit(char *name, char **argv, char **env, int in_child);
int		ft_change_dir(char *ndir);
void	ft_print_cd_error(char *ndir);
int		ft_cd(char **arv);
int		ft_export(char **argv);
void	ft_print_export_error(char *key);
int		ft_unset(char **argv);
int		ft_execute_built_in(char *name, char **argv, char **env, int in_child);
int		ft_treat_prompt(char *str);
int		ft_parenthesis(char *name);
int		ft_execve_built_in_child(const char *name,
			char *const *argv, char *const *env);

#endif
