/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:29:11 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:29:15 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "../wildcard/wildcard.h"
# include <readline/readline.h>
# include <readline/history.h>
# include "../envirement/envirement.h"

typedef struct s_data
{
	char			*content;
	char			c;
	int				first;
	int				type;
	struct s_data	*next;
}	t_data;

typedef struct s_all
{
	void			*str;
	struct s_all	*back;
	struct s_all	*next;
}	t_all;

typedef struct s_others
{
	int				first;
	char			c;
	char			*string;
	int				i;
	int				old;
	int				type;
	int				hd;
	int				position;
	char			*str;
	t_table			*item;
	struct s_init	*init;
}	t_others;

typedef struct s_init
{
	int		i;
	int		end;
	int		first;
	char	c;
	int		boo;
	char	*string;
}	t_init;

int		ft_check_segment(char *str);
int		ft_check_and_token(char *dest);
int		ft_get_new_content(char **content, t_data **ndata, t_others **nothers);
int		ft_read_ndata(t_data *ndata, int type);
int		ft_get_l_for_p(int *l, char *text, int *i, int *type);
int		ft_get_env_cpy(t_others **others, char *result, char **text);
void	ft_replace(char *str, char from, char to);
int		ft_get_join_char(char *str, t_others **others, char **dest);
int		ft_strcmp_pars(char *str);
char	ft_special_chars(char c);
int		check_node_count(int type);
int		ft_get_env(char *str, t_others **others, char **rtn);
int		ft_get_size_result(char *text, t_others **others, int boo, int *n);
int		ft_get_str_env(char	*rtn, t_data **data, size_t n, t_others **others);
int		ft_get_rtn(t_others **others, char *str, char **rtn);
int		ft_join_with_string(t_others **others, char *str, char	**rtn, int j);
int		ft_separate_env(char *rtn, t_data **data, t_others **others, size_t i);
int		ft_is_alpha(char c);
int		ft_strdup_str_env(char *str, size_t size, size_t i, char **dest);
int		ft_alpha_num(char c);
int		ft_other_returns(t_data **l, int n, char *content);
int		ft_applay_separate(t_data *data, int *n);
int		ft_num_qout(char *str, char c, int boo);
t_data	*ft_get_last(t_data *data);
int		ft_check(char *text);
int		ft_is_it_in(char *str, char c);
int		ft_get_type(char c, int i);
char	ft_get_qout(char c);
char	ft_get_char_rv(char c);
void	ft_add_list_back(t_data **head, t_data *newnode);
int		ft_get_all(void **str, size_t size, int bo);
int		ft_skip_space(char *text);
int		ft_rm_p(char *text, int l, int n);
int		ft_get_ather_qo(char *text);
int		ft_last_str(char *text, int n);
int		ft_get_p(char *text, int n, int num, int l);
int		ft_separate_with_char_help(t_others **others, char *text,
			t_data *data, int j);
int		ft_get_s(char *text, t_others **others, int n);
int		ft_get_chr(char chr, t_others **others, char *text, int n);
char	ft_check_chr(char *text, t_others **others, char chr);
int		ft_get_comands(char *text, t_data **data,
			t_table **item, t_others **others);
void	get_start_value(int *i, int *type);
void	ft_re_init(t_init **init);
int		ft_init(t_others **others, t_table **item);
t_data	*ft_new_list(char *param, int type);
int		ft_special(int type, int w);
int		ft_print_errors(char *str, int nbrerr);
int		ft_space_in(char *str, size_t i, char c);
int		ft_get(t_others **others, char *text, t_data **data, int j);
char	*ft_remove_token(char *str, int i, int j);
size_t	ft_strlen(const char *str);
int		ft_strdup_env(char *str, size_t size, char **dest, int boo);
char	*ft_strdup(char *str, size_t size);
int		ft_get_string(t_data **data, char *text, t_others **others);
char	ft_get_rv(char chr);
int		ft_get_position(char *text, char c, size_t l, char *str);
char	*ft_join_with_char(char *s1, char c);
char	*ft_strjoin(char *s1, char *s2, int i, int j);
int		ft_space(char c);
int		ft_other_token(char c);
int		ft_get_token(char *text, int l, int i, int j);
int		ft_apply_parsing(t_data *l, t_data **befor,
			t_data *after, t_data **data);
int		ft_get_new_data(t_data **data);

#endif
