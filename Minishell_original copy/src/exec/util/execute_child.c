/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:22:16 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/14 16:14:50 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	is_ambiguous_redirect(char *filename)
{
	int	i;

	if (!filename || !filename[0])
		return (1);
	i = 0;
	while (filename[i] && (filename[i] == ' ' || filename[i] == '\t'))
		i++;
	while (filename[i])
	{
		if (filename[i] == ' ' || filename[i] == '\t')
			return (1);
		i++;
	}
	return (0);
}

void	check_redirect_error(t_command *cmd)
{
	if (cmd->redirs && is_ambiguous_redirect(cmd->redirs->file) && cmd->is_exp)
	{
		printf("ambiguous redirect\n");
		exit(1);
	}
}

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

static void	exec_builtin_or_command(
	t_command *cmd,
	t_expand *exp, t_command *cmds)
{
	if (ft_is_builtins(cmd, exp->builtins))
	{
		handle_builtins(cmd, exp, cmds);
		exit(exp->shell->exit_status);
	}
	if (!cmd->args[0])
		exit(0);
	if (!cmd->full_path || !cmd->full_path[0])
		exit(0);
	execve(cmd->full_path, cmd->new_arg, exp->shell->env);
	ft_print_error_command('c',
		cmd->new_arg[0], ft_check_error_execve(cmd->new_arg[0]));
	if (cmd->is_exp && ft_strcmp(cmd->args[0], "$?"))
		exit(126);
	exit(127);
}

void	execute_child(
	t_command *cmd,
	t_expand *exp, t_command *cmds)
{
	int save_return_redirection;

	check_redirect_error(cmd);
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
