/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:13:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/21 22:54:51 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	execute_builtin(t_command *cmd,
		t_init_builtins *builtins, t_expand *exp, t_command *cmds)
{
	
	int	saved_stdin;
	int	saved_stdout;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	handle_redirections(cmd, exp);
	handle_builtins(cmd, builtins, exp, cmds);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	
}

int is_ambiguous_redirect(char *filename)
{
	int i;

	if (!filename || !filename[0])
		return (1);
	i = 0;
	while (filename[i])
	{
		if (filename[i] == ' ' || filename[i] == '\t')
			return (1);
		i++;
	}
	return (0);
}

void	execute_child(t_command *cmd,
		t_init_builtins *builtins, t_expand *exp, int prev_pipe_read, t_command *cmds)
{
	// if (cmd->redirs && is_ambiguous_redirect(cmd->redirs->file))
	if (cmd->redirs && is_ambiguous_redirect(cmd->redirs->file) && cmd->is_exp)
    {
        printf("ambiguous redirect\n");
        exit(127);
    }
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);

	if (!exp->shell->env)
		return ;
	if (prev_pipe_read != -1)
	{
		dup2(prev_pipe_read, STDIN_FILENO);
		close(prev_pipe_read);
	}
	if (cmd->next)
	{
		close(cmd->pipe[0]);
		dup2(cmd->pipe[1], STDOUT_FILENO);
		close(cmd->pipe[1]);
	}
	handle_redirections(cmd, exp);
	if (ft_is_builtins(cmd, builtins))
	{
		handle_builtins(cmd, builtins, exp, cmds);
		exit(exp->shell->exit_status);
	}

	if (!cmd->args[0])
		exit(0);
	if (!cmd->full_path)
	{
		ft_print_error_command('c', cmd->new_arg[0], "command not found");
		exit(127);
	}
	if (!cmd->full_path || cmd->full_path[0] == '\0')
		exit(0);
	execve(cmd->full_path, cmd->new_arg, exp->shell->env);

	ft_print_error_command('c', cmd->new_arg[0], ft_check_error_execve(cmd->new_arg[0]));
	// if (cmd->is_quote)
	// 	exit(126);
	exit(127);
}

void	wait_and_cleanup(int *prev_pipe_read, t_shell *shell)
{
	int		status;
	pid_t	pid;
	int		i = 0;

	while (i < shell->nb_pids)
	{
		if (shell->pid[i] <= 0)
		{
			i++;
			continue;
		}
		pid = waitpid(shell->pid[i], &status, 0);
		if (pid == -1)
		{
			perror("waitpid");
			i++;
			continue;
		}
		if (WIFSIGNALED(status))
		{
			int sig = WTERMSIG(status);
			if (sig == SIGINT)
				write(1, "\n", 1);
			else if (sig == SIGQUIT)
				write(1, "Quit\n", 5);
			shell->exit_status = 128 + sig;
			exit__status(shell->exit_status, 0);
		}
		else if (WIFEXITED(status))
		{
			shell->exit_status = WEXITSTATUS(status);
			exit__status(shell->exit_status, 0);
		}
		i++;
	}

	if (*prev_pipe_read != -1)
	{
		close(*prev_pipe_read);
		*prev_pipe_read = -1;
	}
	cleanup_heredocs(shell);
	// free(shell->pid);
}

void prepare_all_heredocs(t_command *cmds, t_expand *exp)
{
	t_command *cmd = cmds;
	t_redir *redir;
	t_list *new_node;
	char *heredoc_path;

	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			redir->heredoc_path = NULL;
			if (redir->type == REDIR_HEREDOC)
			{
				char *filename = ft_strdup(redir->file);
				if (!filename)
					return ;
				
				heredoc_path = generate_heredoc_filename(exp->shell->heredoc_count++);
				if (!heredoc_path)
					return (free(filename), (void)0);

				new_node = ft_listnew_herdoc(heredoc_path);
				if (!new_node)
					return (free(filename), free(heredoc_path), (void)0);

				ft_lstadd_back_heredoc(&exp->shell->heredoc_files, new_node);
				redir->heredoc_path = ft_strdup(heredoc_path);
				int fd_write = open(heredoc_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
				int fd_read = open(heredoc_path, O_RDONLY);
				redir->fd_read = fd_read;
				redir->fd_write = fd_write;
				pid_t pid = fork();
				if (pid == 0)
				{
					signal(SIGINT, SIG_DFL);
					signal(SIGQUIT, SIG_DFL);
					int status_exit = handle_heredoc(filename, heredoc_path, cmd, exp, fd_write);
					free(heredoc_path);
					free(filename);
					exit(status_exit);
				}
				else if (pid < 0)
				{
					perror("fork");
					free(heredoc_path);
					free(filename);
					return ;
				}
				else
				{
					int status;
					waitpid(pid, &status, 0);
					if (WIFSIGNALED(status))
					{
						exp->shell->exit_status = 128 + WTERMSIG(status);
						free(heredoc_path);
						free(filename);
						return ;
					}
					else if (WIFEXITED(status))
					{
						int code = WEXITSTATUS(status);
						if (code != 0)
						{
							exp->shell->exit_status = code;
							free(heredoc_path);
							free(filename);
							return ;
						}
					}
				}
				// else
				// {
				// 	int status;
				// 	waitpid(pid, &status, 0);
				// 	if (WIFSIGNALED(status))
				// 	{
				// 		exp->shell->exit_status = 130;
				// 		exit__status(exp->shell->exit_status, 0);
				// 		free(heredoc_path);
				// 		free(filename);
				// 		return ;
				// 	}
				// }

				free(heredoc_path);
				free(filename);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}

}




void	execute(t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	t_command	*cmd = cmds;
	int			status;


	int count = 0;
	t_command *tmp = cmds;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	exp->shell->exit_status = 0;
	exp->shell->pid = malloc(sizeof(pid_t) * count);
	if (!exp->shell->pid)
		return ;
	exp->shell->nb_pids = count;
	int i = 0;
	prepare_all_heredocs(cmds, exp);
	if (exp->shell->exit_status == 130)
	{
		exit__status(exp->shell->exit_status, 0);
		cleanup_heredocs(exp->shell);
		return ;
	}
	
	while (cmd)
	{
		if (!cmd->next && exp->shell->prev_pipe_read == -1 && ft_is_builtins(cmd, builtins))
		{
			execute_builtin(cmd, builtins, exp, cmds);
			break ;
		}
		if (cmd->next && pipe(cmd->pipe) < 0)
			return (perror("pipe"), (void)0);
		exp->shell->pid[i] = fork();
		if (exp->shell->pid[i] == 0)
			execute_child(cmd, builtins, exp, exp->shell->prev_pipe_read, cmds);
		if (exp->shell->pid[i] < 0)
			return (perror("fork"), (void)0);
		if (exp->shell->prev_pipe_read != -1)
			close(exp->shell->prev_pipe_read);
		if (cmd->next)
			exp->shell->prev_pipe_read = cmd->pipe[0], close(cmd->pipe[1]);
		cmd = cmd->next;
		i++;
	}
	wait_and_cleanup(&exp->shell->prev_pipe_read, exp->shell);
}
