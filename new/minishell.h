/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:31:33 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/24 13:59:00 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef MINISHELL_H
# define MINISHELL_H

/*** LIBRARIES ***/
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <signal.h>
# include <dirent.h>
# include <string.h>
# include <errno.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdbool.h>

/*** DEFINES ***/
# define STDIN 0
# define STDOUT 1
# define STDERR 2

/*** ENUMS ***/
typedef enum e_redir_type
{
    REDIR_IN,
    REDIR_OUT,
    REDIR_APPEND,
    REDIR_HEREDOC
}   t_redir_type;

/*** STRUCTURES ***/
typedef struct s_redir
{
    char            *file;
    t_redir_type    type;
    struct s_redir *next;
} t_redir;

typedef struct s_command
{
    char    **args;
    int     fd_in;
    int     fd_out;
    int     pipe[2];
    t_redir *redirs;
    struct s_command *next;
} t_command;

typedef struct s_shell
{
    char    **env;
    int     exit_status;
    int     heredoc_fd;
    pid_t   pid;
    char **path;
} t_shell;

typedef struct s_init_builtins
{
	char *name;
	int (*func)(char **args, t_shell *shell);
	struct s_init_builtins *next;
} t_init_builtins;

// typedef struct s_init_builtins
// {
//     char **cmd;
// }   t_init_builtins;

/*** FUNCTION PROTOTYPES ***/
/* Main */
void    init_shell(t_shell *shell, char **env);
void    cleanup_shell(t_shell *shell);

/* Lexer & Parser */
t_command *parse_input(char *input, t_shell *shell);
// t_redir    *parse_redirections(char **tokens, int *i);

// /* Execution */
void    execute(t_shell *shell, t_command *cmd, t_init_builtins *builtins);
// void    handle_pipes(t_shell *shell, t_command *cmd);
void    handle_redirections(t_command *cmd);
// void    handle_heredoc(t_shell *shell, t_command *cmd);
void	update_commands(t_command *cmds, t_shell *glob);

// /* Builtins */
void ft_init_builtins(t_init_builtins **builtins);
int	builtin_cd(char **args, t_shell *shell);
int builtin_echo(char **args, t_shell *shell);
int builtin_exit(char **args, t_shell *shell);
int builtin_pwd(char **args, t_shell *shell);


// int	ft_cd(t_init_builtins **builtins);
// int     ft_echo(t_command *cmd);
// int     ft_cd(t_shell *shell, t_command *cmd);
// int     ft_export(t_shell *shell, t_command *cmd);
// int     ft_unset(t_shell *shell, t_command *cmd);
// int     ft_env(t_shell *shell);
// int     ft_exit(t_shell *shell, t_command *cmd);

/* Utils */
char    **ft_split(char *s, char c);
char    *ft_strjoin(char *s1, char *s2);
int	ft_strlen(char *str);
// int     ft_strcmp(const char *s1, const char *s2);
// void    free_array(char **arr);
// void    print_error(char *cmd, char *arg, char *msg);

// /* Signals */
// void    setup_signals(void);
// void    handle_sigint(int sig);
// void    handle_sigquit(int sig);

# include "src/init/init.h"
# include "src/utils/utils.h"
#endif
