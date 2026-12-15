CFLAGS = -Wall -Wextra -Werror

NAME = minishell

FNAME = minishell.c

FBUIN =	built_in/ft_execve_built_in.c \
		built_in/ft_check_flag.c \
		built_in/env.c \
		built_in/pwd.c \
		built_in/exit.c \
		built_in/cd.c \
		built_in/cd_utils.c \
		built_in/export.c \
		built_in/unset.c \
		built_in/parenthesis.c \
		built_in/echo.c

FPRS =	parsing/str_pars/ft_get_commands.c \
    	parsing/expanding/ft_get_from_env.c \
    	parsing/str_pars/ft_print_error.c \
    	parsing/str_pars/ft_init.c \
    	parsing/str_pars/ft_new_list.c \
    	parsing/str_pars/ft_add_list_back.c \
    	parsing/str_pars/ft_strjoin.c \
    	parsing/str_pars/ft_str_utils.c \
		parsing/expanding/ft_separate_env.c \
		parsing/str_pars/ft_all_p.c \
		parsing/str_pars/ft_token.c \
		parsing/expanding/check_env.c \
		parsing/str_pars/checks.c \
		parsing/expanding/ft_pars_env.c \
		parsing/str_pars/ft_get_command_utils.c \
		parsing/str_pars/ft_str_help_pars.c \
		parsing/expanding/ft_pars_env_utils.c \
		parsing/str_pars/ft_get_comm_pa_utils.c \
		parsing/str_pars/ft_get_comm_pa.c \
		parsing/str_pars/ft_other_cheks.c \
		parsing/str_pars/get_new_data.c \
		parsing/str_pars/ft_add_between.c \
		parsing/expanding/ft_pars_env_o_utils.c \
		parsing/str_pars/ft_new_data_utils.c

FEXEC = execution/c_command.c \
		execution/c_data_chunk.c \
		execution/execution.c \
		execution/ft_here_doc.c \
		execution/ft_in_and_out.c \
		execution/ft_check_command.c \
		execution/execution_utils_a.c \
		execution/c_collector.c \
		execution/ft_exit_status.c \
		execution/ft_child_list.c \
		execution/ft_here_doc_utils.c \
		execution/ft_command_setup.c \
		execution/ft_execution_in_shell.c \
		execution/ft_io_utils.c \
		execution/ft_execution_in_child_process.c \
		execution/ft_prompt.c

FENV =	envirement/c_table.c \
		envirement/c_table_utils.c \
		envirement/envirement.c \
		envirement/ft_shell_level.c \
		envirement/envirement_utils.c \
		envirement/envirement_print.c

FSTR =	str/ft_str_utils.c \
		str/ft_str.c \
		str/ft_split.c \
		str/ft_printf.c \
		str/ft_nbr.c

FWDCD = wildcard/ft_pattern_utils.c \
		wildcard/ft_slash_utils_a.c \
		wildcard/ft_slash_utils_b.c \
		wildcard/wildcard.c

FSGNL = signal/signal.c

OWDCD = $(FWDCD:.c=.o)
OSTR = $(FSTR:.c=.o)
OENV = $(FENV:.c=.o)
OEXEC = $(FEXEC:.c=.o)
OPRS = $(FPRS:.c=.o)
OBUIN = $(FBUIN:.c=.o)
ONAME = $(FNAME:.c=.o)
OSGNL = $(FSGNL:.c=.o)

all: $(NAME)

bonus: $(NAME)

$(NAME): $(ONAME) $(OSGNL) $(OSTR) $(OWDCD) $(OENV) $(OEXEC) $(OPRS) $(OBUIN)
	cc $(CFLAGS) $^ -lreadline -o $@

$(ONAME): %.o: %.c execution/execution.h envirement/envirement.h str/ft_str.h parsing/parsing.h built_in/built_in.h wildcard/wildcard.h minishell.h signal/signal.h
	cc $(CFLAGS) -c $< -o $@

$(OWDCD): %.o: %.c wildcard/wildcard.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OENV): %.o: %.c envirement/envirement.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OEXEC): %.o: %.c execution/execution.h envirement/envirement.h str/ft_str.h parsing/parsing.h built_in/built_in.h wildcard/wildcard.h
	cc $(CFLAGS) -c $< -o $@

$(OPRS): %.o: %.c parsing/parsing.h envirement/envirement.h str/ft_str.h wildcard/wildcard.h
	cc $(CFLAGS) -c $< -o $@

$(OSTR): %.o: %.c str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OSGNL): %.o: %.c execution/execution.h envirement/envirement.h str/ft_str.h parsing/parsing.h built_in/built_in.h wildcard/wildcard.h signal/signal.h
	cc $(CFLAGS) -c $< -o $@

$(OBUIN): %.o: %.c execution/execution.h envirement/envirement.h str/ft_str.h parsing/parsing.h built_in/built_in.h wildcard/wildcard.h signal/signal.h built_in/built_in.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(ONAME) $(OWDCD) $(OSTR) $(OENV) $(OEXEC) $(OPRS) $(OBUIN) $(OSGNL)

fclean: clean
	rm -f $(NAME)

re: fclean all
