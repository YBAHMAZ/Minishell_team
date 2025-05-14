/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:13:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:38:54 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


void execute(t_shell *shell, t_command *cmds, t_init_builtins *builtins , t_expand *exp)
{
	t_command *cmd = cmds;
	int prev_pipe_read = -1;
	int status;
    
	while (cmd)
	{
		// printf("-{%s}\n", cmd->args[0]);
		if (!cmd->next && ft_is_builtins(cmd, builtins))
        {
			int saved_stdin = dup(STDIN_FILENO);
            int saved_stdout = dup(STDOUT_FILENO);
			
            handle_redirections(cmd, exp);
			
            handle_builtins(cmd, shell, builtins, exp);
			
            dup2(saved_stdin, STDIN_FILENO);
            dup2(saved_stdout, STDOUT_FILENO);
			
            close(saved_stdin);
            close(saved_stdout);
			
            cmd = cmd->next;
            continue;
        }

		if (cmd->next && pipe(cmd->pipe) < 0)
		{
			perror("pipe");
			return;
		}
		pid_t pid = fork();
		if (pid == 0)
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

			handle_redirections(cmd, exp);

			if (ft_is_builtins(cmd, builtins))
			{
				handle_builtins(cmd, shell, builtins, exp);
				exit(shell->exit_status);
			}

			if (execve(cmd->args[0], cmd->args, shell->env) == -1)
			{
				if (false)
					ft_print_error_command('b', cmd->args[0]);
				else
					ft_print_error_command('c', cmd->args[0]);
			}
			exit(127);
		}
		else if (pid > 0)
		{
			shell->pid = pid;
			if (prev_pipe_read != -1)
				close(prev_pipe_read);

			if (cmd->next)
			{
				close(cmd->pipe[1]);
				prev_pipe_read = cmd->pipe[0];
			}
		}
		else
		{
			perror("fork");
			return;
		}
		cmd = cmd->next;
	}

	while (wait(&status) > 0)
        shell->exit_status = status >> 8;
    
    if (prev_pipe_read != -1)
		close(prev_pipe_read);
}
