/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:17 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/26 16:12:36 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_STR_H
# define FT_STR_H

# include <stdlib.h>
# include <unistd.h>

size_t	ft_strlen_str(char *str, int c);
char	*ft_strchr_str(char *str, size_t size, int c);
int		ft_strcmp_str(char *s1, char *s2, size_t size);
void	ft_strfill(char	*str, int c, size_t size);
void	ft_strcpy(char *s1, char *s2, size_t size);
char	*ft_strdup_str(char *str, size_t size);
char	*ft_strjoin_str(char *s1, char *s2, size_t s1_size, size_t s2_size);
char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size);
char	**ft_split_str(char *str, char target, char *addon);
void	ft_free_str(char **words);

void	ft_printf(int fd, char *str, char **args);
void	ft_printnbr(int fd, long nbr);

size_t	ft_nbrlen(int nbr);
void	ft_itoa(int nbr, char *result, size_t size);

void	ft_close(int fd);

#endif