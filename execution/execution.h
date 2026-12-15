/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:11 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/26 20:27:13 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <fcntl.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include "../parsing/parsing.h"
# include "../built_in/built_in.h"

/*A struct to split portions of t_data's*/
typedef struct s_data_chunk
{
	t_data				*chunk;
	int					type;
	struct s_data_chunk	*next;
}						t_data_chunk;
typedef struct s_command
{
	char	*name;
	char	**argv;
	char	**env;
	int		in;
	int		out;
	int		to_close;
	int		is_built_in;
	int		failed;
	int		parethesis;
}			t_command;
typedef struct s_child_process
{
	int						pid;
	struct s_child_process	*next;
}							t_child_process;
/*A struct to collect data in one spot for easy deallocation*/
typedef struct s_collector
{
	t_data_chunk	*chunks;
	t_child_process	*child_processes;
	int				here_doc[17];
	char			*tmp_files[17];
	int				get_us;
	int				delete_hd;
	int				tty_in;
	int				tty_out;
}					t_collector;

/*Adds a new chunk to the end of the chunks list*/
int			ft_addchunk(t_data_chunk **chunks,
				t_data *start, t_data *finish, int type);
void		ft_destroy_chunks(t_data_chunk **chunks);

int			ft_convert_to_chunks(t_data *data, t_data_chunk **chunks);
int			ft_execute_chunks(void);
int			ft_process_chunc(t_data_chunk *chunks);
size_t		ft_cmdlen(t_data *data);

void		ft_set_command_env(t_command *command,
				char *name, char **argv, char **env);
void		ft_set_command_io(t_command *command,
				int in, int out, int to_close);
void		ft_clean_command(t_command	command);
int			ft_init_in_and_out(void);
void		ft_rotate_fd(void);

int			ft_here_doc(char *limitter, int *in, char **tmp);

int			ft_openio(int io[2], t_data *data);
int			ft_checkcmd(char	*cmd, char **path, char **result, int type);

t_collector	*ft_get_collector(void);
void		ft_clean_collector(int degree);

int			ft_is_built_in(char *cmd);

int			ft_exit_status(int status);
int			ft_get_exit(void);

int			ft_add_new_child(t_child_process **children, int pid);
void		ft_destroychildren(t_child_process **children);

int			ft_isdir(char *dir);

void		ft_free_heredoc(int delete_hd);
size_t		ft_get_shortest(char *line);
int			ft_write_and_expand(t_table *env, int fd, char *line, int expand);
int			ft_remove_quotes(char **limitter);
char		*ft_get_tmp_file_name(void);
int			ft_open_herdocs(t_data *data);

int			ft_get_to_pipe(t_command *command,
				t_data **data, char	*p, char **env);

int			ft_execute_in_shell(t_data **data,
				int integers[2][2], char *envc[]);

void		ft_init_fd(int fd[2]);
int			ft_redirect(int new_fd, int og_fd);

int			ft_choose_method(t_data *data);
int			ft_execute_in_chp(t_data **data, int integers[2][2], char *envc[]);

int			ft_treat_ps(char *data, char **prompt);

int			ft_choose_value(int in, int out);

#endif