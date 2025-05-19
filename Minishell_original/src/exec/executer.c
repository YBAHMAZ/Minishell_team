/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:13:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/12 23:44:53 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	execute_builtin(t_command *cmd, t_shell *shell,
		t_init_builtins *builtins, t_expand *exp)
{
	int	saved_stdin;
	int	saved_stdout;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	handle_redirections(cmd, exp, shell);
	handle_builtins(cmd, shell, builtins, exp);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
}

// void	

void	execute_child(t_command *cmd, t_shell *shell,
		t_init_builtins *builtins, t_expand *exp, int prev_pipe_read)
{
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
	handle_redirections(cmd, exp, shell);
	if (ft_is_builtins(cmd, builtins))
	{
		handle_builtins(cmd, shell, builtins, exp);
		exit(shell->exit_status);
	}
	// if (cmd->type_spec == 1)
	// {
	// 	execve(cmd->str_spec[0], cmd->str_spec, shell->env);
	// 	ft_print_error_command('c', cmd->str_spec[0], ft_check_error_execve(cmd->str_spec[0]));
	// }
	// else
	// {
	execve(cmd->new_arg[1], cmd->new_arg + 1, shell->env);
	ft_print_error_command('c', cmd->new_arg[0], ft_check_error_execve(cmd->new_arg[0]));
	// }
	exit(127);
}

void	wait_and_cleanup(int *prev_pipe_read, t_shell *shell)
{
	int	status;

	while (wait(&status) > 0)
		shell->exit_status = status >> 8;
	if (*prev_pipe_read != -1)
	{
		close(*prev_pipe_read);
		*prev_pipe_read = -1;
	}
}

void	execute(t_shell *shell, t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	t_command	*cmd = cmds;
	int			prev_pipe_read = -1;
	int			status;

	while (cmd)
	{
		if (!cmd->next && prev_pipe_read == -1 && ft_is_builtins(cmd, builtins))
		{
			execute_builtin(cmd, shell, builtins, exp);
			break ;
		}
		if (cmd->next && pipe(cmd->pipe) < 0)
			return (perror("pipe"), (void)0);
		shell->pid = fork();
		if (shell->pid == 0)
			execute_child(cmd, shell, builtins, exp, prev_pipe_read);
		if (shell->pid < 0)
			return (perror("fork"), (void)0);
		if (prev_pipe_read != -1)
			close(prev_pipe_read);
		if (cmd->next)
			prev_pipe_read = cmd->pipe[0], close(cmd->pipe[1]);
		cmd = cmd->next;
	}
	wait_and_cleanup(&prev_pipe_read, shell);
}
