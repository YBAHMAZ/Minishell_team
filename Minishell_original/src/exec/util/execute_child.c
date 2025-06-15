/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:22:16 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/15 15:47:17 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static void	setup_pipe_io(t_command *cmd, t_expand *exp)
{
	if (exp->shell->prev_pipe_read != -1)
	{
		dup2(exp->shell->prev_pipe_read, STDIN_FILENO);
		close(exp->shell->prev_pipe_read);
	}
	if (cmd->next)
	{
		close(cmd->pipe[0]);
		dup2(cmd->pipe[1], STDOUT_FILENO);
		close(cmd->pipe[1]);
	}
}
/*

static void	exec_builtin_or_command(
	t_command *cmd,
	t_expand *exp, t_command *cmds)
{
	if (ft_is_builtins(cmd, exp->builtins))
	{
		handle_builtins(cmd, exp, cmds);
		exit(exp->shell->exit_status);
	}
	if (cmd->new_arg[0] ==  NULL)
	{
		exit(0);
	}
	// if (cmd->full_path == NULL)
	// 	(ft_print_error_command('b', cmd->new_arg[0],
	// 			ft_check_error_execve(cmd->new_arg[0])), exit(127));

	struct stat path_stat;
	if (cmd->full_path == NULL)
	{
		if (stat(cmd->new_arg[0], &path_stat) != 0) {
			// perror("stat");
			if (S_ISDIR(path_stat.st_mode))
				(ft_print_error_command('b', cmd->new_arg[0], "is a directory.\n"), exit(126));
		}
		else
			(ft_print_error_command('b', cmd->new_arg[0],
				ft_check_error_execve(cmd->new_arg[0])), exit(127));
	}

	execve(cmd->full_path, cmd->new_arg, exp->shell->env);
	ft_print_error_command('c',
		cmd->new_arg[0], ft_check_error_execve(cmd->new_arg[0]));
	printf("----------------------> %s\n", cmd->full_path);
	exit(126);
}

*/
static void	exec_builtin_or_command(
	t_command *cmd,
	t_expand *exp, t_command *cmds)
{
	struct stat path_stat;

	if (ft_is_builtins(cmd, exp->builtins))
	{
		handle_builtins(cmd, exp, cmds);
		exit(exp->shell->exit_status);
	}
	if (cmd->new_arg[0] ==  NULL)
	{
		exit(0);
	}
	if (cmd->full_path == NULL)
	{
		if (cmd->new_arg[0][0] == '.')
		{
			if (stat(cmd->new_arg[0], &path_stat) == 0)
			{
				if (S_ISDIR(path_stat.st_mode))
				{
					(ft_print_error_command('b', cmd->new_arg[0],
						" Is a directory"), exit(126));
				}
			}
			if (access(cmd->new_arg[0], F_OK) == 0 && access(cmd->new_arg[0], R_OK) == -1)
				(ft_print_error_command('b', cmd->new_arg[0],
					" Permission denied"), exit(126));
			(ft_print_error_command('b', cmd->new_arg[0],
						ft_check_error_execve(cmd->new_arg[0])));
			exit(127);
		}
		if (stat(cmd->new_arg[0], &path_stat) == 0)
		{
			if (S_ISDIR(path_stat.st_mode))
			{
				(ft_print_error_command('b', cmd->new_arg[0],
					" 1 Is a directory"));
				if (cmd->new_arg[0][0] == '.' || cmd->new_arg[0][0] != '/')
					exit(127);
				exit(126);
			}
		}
		else
			(ft_print_error_command('b', cmd->new_arg[0],
				ft_check_error_execve(cmd->new_arg[0])), exit(127));
	}
	execve(cmd->full_path, cmd->new_arg, exp->shell->env);
	ft_print_error_command('c',
		cmd->new_arg[0], ft_check_error_execve(cmd->new_arg[0]));
	exit(127);
}

void	execute_child(
	t_command *cmd,
	t_expand *exp, t_command *cmds)
{
	int save_return_redirection;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (!exp->shell->env)
		return ;
	setup_pipe_io(cmd, exp);
	save_return_redirection = handle_redirections(cmd, exp);
	if (save_return_redirection == 0 || save_return_redirection == 1)
		exit(save_return_redirection);
	exec_builtin_or_command(cmd, exp, cmds);
}
