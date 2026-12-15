/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_collector.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:56 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:53:54 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

t_collector	*ft_get_collector(void)
{
	static t_collector	collector = {NULL, NULL, {-1}, {NULL}, 0, 1, -2, -2};

	return (&collector);
}

int	ft_init_in_and_out(void)
{
	t_collector	*c;

	c = ft_get_collector();
	if (c->tty_in != -2)
		return (1);
	c->tty_in = dup(0);
	if (c->tty_in == -1)
		return (c->tty_in = -2, 0);
	c->tty_out = dup(1);
	if (c->tty_out == -1)
		return (ft_close(c->tty_in), c->tty_in = -2, c->tty_out = -2, 0);
	return (1);
}

void	ft_rotate_fd(void)
{
	t_collector	*c;
	int			std_in;
	int			std_out;

	c = ft_get_collector();
	if (c->tty_in == -2)
		return ;
	std_in = dup(0);
	if (std_in == -1)
		return (ft_clean_collector(8));
	std_out = dup(1);
	if (std_out == -1)
		return (ft_clean_collector(8), ft_close(std_in));
	if (!ft_redirect(c->tty_in, 0) || !ft_redirect(c->tty_out, 1))
		return (ft_clean_collector(8), ft_close(std_in), ft_close(std_out));
	c->tty_in = std_in;
	c->tty_out = std_out;
}

void	ft_clean_collector(int degree)
{
	t_collector	*c;

	c = ft_get_collector();
	if (degree - 8 >= 0)
	{
		(ft_close(c->tty_in), ft_close(c->tty_out),
			c->tty_in = -2, c->tty_out = -2);
		degree -= 8;
	}
	if (degree - 4 >= 0)
	{
		ft_free_heredoc(c->delete_hd);
		c->delete_hd = 1;
		degree -= 4;
	}
	if (degree - 2 >= 0)
	{
		ft_destroychildren(&c->child_processes);
		degree -= 2;
	}
	if (degree - 1 >= 0)
		ft_destroy_chunks(&c->chunks);
}
