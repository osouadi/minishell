/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parenthesis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:17 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/24 21:14:51 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_execute(t_data *data)
{
	t_collector	*collector;

	collector = ft_get_collector();
	if (!ft_convert_to_chunks(data, &collector->chunks))
		return (0);
	if (!ft_execute_chunks())
		return (ft_clean_collector(1), 0);
	ft_clean_collector(1);
	return (1);
}

int	ft_treat_prompt(char *str)
{
	t_data		*data;
	t_others	*o;
	int			result;

	if (!str)
		return (ft_printf(1, "exit\n", NULL), 0);
	if (*str)
		add_history(str);
	result = ft_get_comands(str, &data, ft_envirement(), &o);
	free(str);
	if (!result)
		return (ft_exit_status(2), 0);
	if (result == -1)
		return (ft_exit_status(2));
	if (!data)
		return (1);
	if (!ft_execute(data))
		return (0);
	return (1);
}

int	ft_check_for_double_recursion(char *str)
{
	size_t	i;
	size_t	lvl;
	int		issep;	

	if (!ft_strchr_str(str, ft_strlen_str(str, 0), '('))
		return (1);
	i = 0;
	issep = 0;
	lvl = 0;
	while (str[i])
	{
		if (str[i] == '(')
			lvl++;
		else if (str[i] == ')')
			lvl--;
		if (!lvl && (str[i] == '>' || str[i] == '<' || str[i] == '|'
				|| (str[i] == '|' && str[i + 1] == '|')
				|| (str[i] == '&' && str[i + 1] == '&')))
			issep = 1;
		i++;
	}
	return (issep);
}

int	ft_parenthesis(char *name)
{
	size_t		size;
	char		*prompt;
	long		result;

	ft_get_all(NULL, 0, 1);
	ft_get_collector()->delete_hd = 0;
	ft_clean_collector(7);
	if (!ft_signal_event(SIGINT, ft_parenthesis_handler)
		|| !ft_signal_event(SIGQUIT, ft_parenthesis_handler))
		return (1);
	size = ft_strlen_str(name, 0) - 2;
	prompt = ft_strdup_str(&name[1], size);
	if (!prompt)
		return (1);
	if (!ft_check_for_double_recursion(prompt))
		return (free(prompt), 1);
	if (!ft_treat_prompt(prompt))
		return (1);
	ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &result);
	return (result);
}
