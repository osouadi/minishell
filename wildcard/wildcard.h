/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:38 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/03 14:44:13 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WILDCARD_H
# define WILDCARD_H

# include <dirent.h>
# include <stdio.h>
# include <sys/stat.h>
# include "../str/ft_str.h"

char	*ft_mix(char *s1, char *s2);

char	*ft_get_check_name(char *name);
size_t	ft_getlastslash(char *pattern, size_t size);
size_t	ft_getfirstslash(char *pattern, size_t size);
int		ft_has_slasha(char *name, char *pattern,
			char **result, unsigned char isdir);
int		ft_has_slashb(char *name, char *pattern,
			char **result, unsigned char isdir);
int		ft_check_for_end(char *name, char *pattern, size_t p_size);
char	*ft_add_dir_end(char *name, char *pattern, size_t size);
int		ft_choose_visibilty(char *pattern);
int		ft_check_for_visibility(char *name,
			unsigned char isdir, int visibility);

int		ft_treat_if_here(char *ishere, char **result);

int		ft_check_pattern(char *name[2],
			char *pattern, char **result, unsigned char isdir);

int		ft_get_wildcard(char *path, char *pattern, char **result);

#endif