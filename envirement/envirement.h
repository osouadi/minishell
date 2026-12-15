/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envirement.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:50 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:48:51 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENVIREMENT_H
# define ENVIREMENT_H

# include <linux/limits.h>
# include "../str/ft_str.h"

typedef struct s_table
{
	struct s_table	*next;
	char			*key;
	char			*value;
	int				visibility;
}					t_table;

t_table	**ft_envirement(void);

int		ft_addrow(t_table **table, char *key, char *value, int visibility);
t_table	*ft_getrow(t_table *table, char *key);
char	*ft_get_value(t_table *env, char *key);
void	ft_destroytable(t_table **table);
void	ft_removerow(t_table **table, char *key);

int		ft_stol_ptr(char *str, long *nbr);

int		ft_update_shell_lvl(t_table **env);
int		ft_addcopy_to_env(char *key,
			char *value, int visbility);

int		ft_get_envirement(char *v[]);
int		ft_adddefault(t_table **env, char *name);
void	ft_printenv(void);
void	ft_printexport(void);
char	**ft_get_argenv(t_table *env);
int		ft_isnbr(char *str);

#endif