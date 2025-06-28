/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:31:33 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 16:59:22 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* ************************************************************************** */
/*                               INCLUDED LIBS                                */
/* ************************************************************************** */

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <signal.h>
# include <errno.h>
# include <limits.h>
# include <readline/readline.h>
# include <readline/history.h>

/* ************************************************************************** */
/*                                   ENUMS                                    */
/* ************************************************************************** */

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}	t_redir_type;

/* ************************************************************************** */
/*                                  STRUCTS                                   */
/* ************************************************************************** */

typedef struct s_redir
{
	char			*file;
	int				fd_read;
	int				fd_write;
	t_redir_type	type;
	int				is_aimbeg;
	struct s_redir	*next;
}	t_redir;

typedef struct s_new
{
	char			*str_spec;
	int				index;
	int				node;
	struct s_new	*next;
}	t_new;

typedef struct s_command
{
	char				**args;
	char				**new_arg;
	int					fd_in;
	int					fd_out;
	int					pipe[2];
	t_redir				*redirs;
	int					node;
	int					is_quote;
	char				*full_path;
	int					is_exp;
	struct s_command	*next;
}	t_command;

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}	t_list;

typedef struct s_shell
{
	int		stop_heredoc;
	char	**env;
	int		saved_stdin;
	int		saved_stdout;
	int		exit_status;
	int		heredoc_count;
	pid_t	*pid;
	char	**path;
	char	*cwd;
	int		prev_pipe_read;
	int		nb_pids;
	t_list	*heredoc_files;
}	t_shell;

typedef struct s_env
{
	int				show;
	char			*key;
	char			*value;
	struct s_env	*back;
	struct s_env	*next;
}	t_env;

typedef struct s_expand	t_expand;

typedef struct s_init_builtins
{
	char					*name;
	int						(*func)(
			char **args,
			t_shell *shell,
			t_expand *exp,
			t_command *cmds);
	struct s_init_builtins	*next;
}	t_init_builtins;

typedef struct s_expand
{
	int					k;
	int					i;
	int					s;
	int					index;
	char				*new;
	char				*delimiter;
	char				*filename;
	char				*heredoc_path;
	t_shell				*shell;
	t_env				*env;
	t_new				*new_spec;
	int					is_redir;
	int					fail;
	t_init_builtins		*builtins;
}	t_expand;

/* ************************************************************************** */
/*                            FUNCTION PROTOTYPES                             */
/* ************************************************************************** */

/* ------------------------------- Main ------------------------------------- */

int			init_shell(t_shell *shell, t_env *env);
int			init_expand(char **env, t_expand *exp);
int			init_all(t_expand **exp, char **envp);
int			func_execute(t_command *cmds, t_init_builtins *b, t_expand *exp);
void		handle_input_loop(t_expand *exp);
void		clean_exit(t_expand *exp);
int			next_phase_main(t_command *cmds, t_expand *exp, char *input);
int			check_return_func(char *input, t_command **cmds, t_expand *exp);
int			ft_check_herdoc(t_command *cmds);
void		ft_print_error_command(char c, char *str, char *str2);

/* ----------------------------- Parser ------------------------------------- */

int			ft_main_parsing(char *inp, t_command **cmd_list, t_expand *exp);
int			initialize_cmd_members(t_command **cmd, char **token);
int			ft_check_error(char *inp);
int			ft_strcmp(char *s1, char *s2);
int			ft_strncmp(char *s1, char *s2, int len);
char		*ft_strdup(char *str);
int			ft_strlen(char *str);
char		*ft_strjoin(char *s1, char *s2);
int			ft_lstadd_back_command(t_command **lst, t_command *new);
int			ft_lstadd_back_redir(t_redir **lst, t_redir *new);
int			ft_lstadd_back_env(t_env **lst, t_env *new);
int			ft_lstadd_back_spec(t_new **lst, t_new *new);
t_new		*ft_lstnew_spec(char *str_spec, int index, int node);
t_redir		*ft_lstnew_redir(char *file, t_redir_type type, int aimbeg);
t_env		*ft_lstnew_env(char *env, int show);
void		ft_lstclear_env(t_env **lst);
void		ft_print_error(char c);
void		ft_free_array(char **arr);
int			ft_is_separated(char *inp);
void		filling_inside_quote(char *inp, char *new, int *i, int *j);
char		*ft_update_input(char *inp);
int			ft_update_inp_len(char *inp);
int			ft_is_token_valid(char *inp);
void		ft_skip_inside_quote(int *i, char *inp);
int			ft_valid_cmd(t_command *cmd);
int			ft_expanding(t_command *cmd, t_expand *exp, int n, char **heredoc);
int			ft_check_env_var(t_command *cmd, char **str, t_expand *exp, int n);
char		*edit_redir_file(char *delimiter);
int			check_after_dollar(char *delimiter);
char		*ft_replace_it(char *var, t_expand *exp, int n);
int			ft_count_expand_len(char *var, t_expand *exp, int n);
int			ft_is_digit(char c);
int			ft_is_alpha(char c);
int			ft_realloc_args(t_command *cmd, t_expand *exp);
int			ft_extract_key_value(char *env, char **key, char **value);
char		*ft_update_args(char *str);
int			is_contain_quote(char *str);
int			check_redirection(char *inp, int *i);
int			check_pipe(char *inp);
int			check_quote(char *inp, char t, int *i);
void		ft_get_env_value(t_expand *exp, char *var, int n);
int			get_env_value_len(char *var, int *i, t_env *env);
void		skip_end_of_quote(char *var, int *i, int *len, char c);
int			ft_exit_status_len(t_expand *exp);
int			count_double_quote(char *var, int *i, int *len, t_expand *exp);
int			ft_exit_status(t_expand *exp, t_shell *shell);

/* ---------------------------- Execution ----------------------------------- */

int			execute(t_command *cmd, t_expand *exp);
void		update_commands(
				t_command *cmds, t_shell *shell, t_init_builtins *b);
int			handle_redirections(t_command *cmd, t_expand *exp);
int			handle_heredoc(t_command *cmd, t_expand *exp, int fd);
int			handle_builtins(t_command *cmd, t_expand *exp, t_command *cmds);
int			ft_is_builtins(t_command *cmd, t_init_builtins *builtins);
char		*ft_check_error_execve(char *str);
t_list		*ft_listnew_herdoc(char *content);
int			ft_lstadd_back_heredoc(t_list **lst, t_list *new);
void		cleanup_heredocs(t_shell *shell);
int			prepare_all_heredocs(t_command *cmds, t_expand *exp);
void		wait_and_cleanup(
				t_command *cmds,
				int *prev_pipe_read,
				t_shell *shell,
				int count);
void		execute_builtin(t_command *cmd, t_expand *exp, t_command *cmds);
void		execute_child(t_command *cmd, t_expand *exp, t_command *cmds);
int			open_redirection_file(
				t_redir *redir, t_command *cmd, t_expand *exp);
char		*generate_heredoc_filename(int index);
void		ft_putchar_fd(char c, int fd);
void		ft_putendl_fd(char *s, int fd);
int			handel_ctl(int status, int flag);
void		sigint_heredoc(int sig);
int			lent_of_list(char **list);
char		*ft_strjoin_update_commands(char *s1, char *s2);
void		cleanup_all_heredoc_fds(t_command *cmds);
void		execute_heredoc_fork(
				t_command *cmds,
				t_command *cmd,
				t_expand *exp,
				t_redir *redir);
void		setup_pipe_io(t_command *cmd, t_expand *exp);
void		error_fork(t_command *cmd, t_expand *exp);
void		error_pipe(t_expand *exp);
void		cheak_heredoc(t_shell *shell, int code);
void		print_error_child(char *str);

/* ----------------------------- Prompt ------------------------------------- */

char		*build_prompt(char *env_cwd);

/* ---------------------------- Builtins ------------------------------------ */

int			ft_init_builtins(t_init_builtins **builtins);
int			builtin_cd(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			builtin_echo(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			builtin_exit(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			builtin_pwd(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			ft_built_export(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			add_variables_in_env(char *args, t_env **env);
int			ft_built_unset(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);
int			builtin_env(
				char **args, t_shell *shell, t_expand *exp, t_command *cmds);

/* ----------------------------- Utils -------------------------------------- */

char		**ft_split(char *s, char *sep);
int			count_w(char *s, char *sep);
int			check_is_seperate(char c, char *sep);
char		*ft_itoa(int n);
char		*ft_strchr(char *s, int c);
char		*ft_strrchr(char *s, int c);
void		update_cwd(t_shell *shell, t_env *env);
char		*ft_getenv(t_env *env, char *str);
int			ft_strtoll(const char *str, long long *out);
char		**str_envp(t_env *env);
int			ft_isdigit(int c);
void		free_old_shell(t_shell *shell);
void		update_shell(t_shell *shell, t_env *env);
int			check_pwd(t_env *env, char *str);

/* ---------------------------- Signals ------------------------------------- */

void		handle_signal(int sig);
int			setup_signals(void);
int			exit__status(int status, int flag);

/* ------------------------------ Free -------------------------------------- */

void		free_redirs(t_redir *redir);
void		ft_free_split(char **split, int i);
void		free_command_list(t_command **cmd, t_expand *exp);
void		free_shell(t_shell *shell);
void		free_builtins(t_init_builtins *builtins);
void		free_spec(t_new *spec);
void		ft_free_expand(t_expand *expand);

#endif
