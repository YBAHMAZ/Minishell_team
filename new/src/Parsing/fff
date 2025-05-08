/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:15:44 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/08 15:46:06 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include <stdlib.h>
# include <signal.h>
# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>

//?________________________________For Parsing________________________________

//!		<	➜	REDIR_IN	➜	read from file
//!		>	➜	REDIR_OUT	➜	write (truncate) to file
//!		>>	➜	REDIR_APPEND	➜	write (append) to file
//!		<<	➜	REDIR_HEREDOC	➜	read input from inline (heredoc)
typedef enum s_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}	t_redir_type;

//!		file ➜	store name file after found redirection
//!		type ➜	type of redirection
typedef struct s_redir
{
	char			*file;
	t_redir_type	type;
	struct s_redir	*next;
}	t_redir;

//!		args	➜	store commands
//!		fd_in	➜	fd input
//!		fd_out	➜	fd out
//!		pipe	➜	for store fd
//!		redirs	➜	pointer to struct s_redir
typedef struct s_command
{
	char				**args;
	int					fd_in;
	int					fd_out;
	int					pipe[2];
	t_redir				*redirs;
	int					type_spec;
	char				**str_spec;
	struct s_command	*next;
}	t_command;


//!		key		➜	name of environment variable
//!		value	➜	value of environment variable
//!		back	➜	pointer to back node
typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*back;
	struct s_env	*next;
}	t_env;



typedef struct s_expand
{
	int		k;
	int		i;
	char	*new;
	t_env	*env;
	t_env	*head;
} t_expand;

int			ft_main_parsing(char *inp, t_command **command_list, t_env *env);
int			ft_check_error(char	*inp);
int			ft_strstr(char *haystack, char *needle);
int			ft_strcmp(char *s1, char *s2);
int			ft_strncmp(char *s1, char *s2, int len);
char		*ft_strdup(char *str);
char		*ft_strndup(char *str, int n);
int			ft_strlen(char *str);
char		**ft_split(char *s, char c);
char		*ft_strjoin(char *s1, char *s2);
int			ft_lstadd_back_command(t_command **lst, t_command *new);
int			ft_lstadd_back_redir(t_redir **lst, t_redir *new);
int			ft_lstadd_back_env(t_env **lst, t_env *new);
t_command	*ft_lstnew_command(char **args);
t_redir		*ft_lstnew_redir(char *file, t_redir_type type);
t_env		*ft_lstnew_env(char *env);
void		ft_lstclear_cmd(t_command **lst);
void		ft_lstclear_env(t_env **lst);
void		ft_print_error(char c);
void		ft_free_array(char **arr);
int			ft_is_separated(char *inp);
char		*ft_update_input(char *inp);
int			ft_is_token_valid(char *inp);
int			ft_valid_cmd(t_command *cmd);
int			ft_expanding(t_command *cmd, t_env *env);
char		*ft_replace_it(char *var, t_env *env);
int			ft_count_expand_len(char *var, t_env *env);
int			ft_is_digit(char c);
int			ft_is_alpha(char c);
int			ft_extract_key_value(char *env, char **key, char **value);
char 		*ft_readline(const char *prompt);
int			ft_built_export(t_command *cmd, t_env *env);
//?	____________________________________________________________________________

#endif