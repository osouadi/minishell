/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_io_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:42 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:53:23 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	ft_same_file(int fd1, int fd2)
{
	struct stat	stat1;
	struct stat	stat2;

	if (fstat(fd1, &stat1) < 0)
		return (-1);
	if (fstat(fd2, &stat2) < 0)
		return (-1);
	return ((stat1.st_dev == stat2.st_dev) && (stat1.st_ino == stat2.st_ino));
}

int	ft_redirect(int new_fd, int og_fd)
{
	int	check;

	if (new_fd < 0)
		return (1);
	check = ft_same_file(new_fd, og_fd);
	if (check == -1)
		return (0);
	else if (check)
		return (ft_close(new_fd), 1);
	if (dup2(new_fd, og_fd) == -1)
		return (0);
	ft_close(new_fd);
	return (1);
}

void	ft_init_fd(int fd[2])
{
	fd[0] = -2;
	fd[1] = -2;
}
