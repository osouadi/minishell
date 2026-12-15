/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_new_data.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:31:22 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:31:23 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static int	ft_add_between_new(t_data **befor,
		t_data *after, t_data *ndata, t_data **data)
{
	t_data	*last;

	last = ft_get_last(ndata);
	if (*befor != 0)
		(*befor)->next = ndata;
	else
		*data = ndata;
	last->next = after;
	*befor = last;
	return (1);
}

static int	ft_mstru_new(t_data **ndata, t_others **nothers, t_data **l)
{
	int		n;
	int		m;
	char	*content;

	*ndata = 0;
	m = 1;
	*nothers = 0;
	content = (*l)->content;
	if (!ft_get_all((void **)nothers, sizeof(t_others), 0))
		return (0);
	if (!ft_init(nothers, ft_envirement()))
		return (0);
	if (!ft_check_segment(content))
		m = 2;
	if ((*l)->type != 4 && ft_is_it_in((*l)->content, '$')
		&& !ft_is_it_in((*l)->content, '('))
	{
		n = ft_get_env((*l)->content, nothers, &(*l)->content);
		if (!ft_other_returns(l, n, content))
			return (0);
	}
	return (m);
}

static int	ft_apply_remove_new(t_data *l, t_data **befor)
{
	l->content = l->content;
	*befor = l;
	return (1);
}

static int	ft_apply_expanding_new(t_data *l, t_data **befor,
		t_data *after, t_data **data)
{
	t_others	*nothers;
	t_data		*ndata;
	char		*content;
	int			n;

	n = ft_mstru_new(&ndata, &nothers, &l);
	if (!n)
		return (n);
	content = l->content;
	ft_applay_separate(*data, &n);
	if (ft_space_in(content, 0, 0) && n != 3)
	{
		nothers->type = l->type;
		if (!ft_separate_env(content, &ndata, &nothers, 0))
			return (0);
		if (!ft_add_between_new(befor, after, ndata, data))
			return (0);
		return (1);
	}
	if (!ft_apply_remove_new(l, befor))
		return (0);
	return (1);
}

int	ft_get_new_data(t_data **data)
{
	t_data	*after;
	t_data	*befor;
	t_data	*old;

	old = *data;
	befor = NULL;
	while (old)
	{
		after = old->next;
		ft_apply_expanding_new(old, &befor, after, data);
		old = old->next;
	}
	return (1);
}
