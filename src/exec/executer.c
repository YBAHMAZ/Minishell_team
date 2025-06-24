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

static int	count_commands(t_command *cmds)
{
	int			count;
	t_command	*tmp;

	count = 0;
	tmp = cmds;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	return (count);
}

static int	init_shell_exec_data(t_expand *exp, int count)
{
	int	i;

	i = 0;
	exp->shell->exit_status = 0;
	exp->shell->nb_pids = 0;
	exp->shell->pid = NULL;
	exp->shell->pid = malloc(sizeof(pid_t) * count);
	if (!exp->shell->pid)
		return (0);
	exp->shell->nb_pids = count;
	while (i < count)
	{
		exp->shell->pid[i] = -1;
		i++;
	}
	return (1);
}

static void	handle_fork_execution(t_command *cmd,
		t_expand *exp, t_command *cmds, int *i)
{
	if (cmd->next && pipe(cmd->pipe) < 0)
	{
		error_pipe(exp);
		return ;
	}
	exp->shell->pid[*i] = fork();
	if (exp->shell->pid[*i] == 0)
		execute_child(cmd, exp, cmds);
	if (exp->shell->pid[*i] < 0)
	{
		error_fork(cmd, exp);
		return ;
	}
	if (exp->shell->prev_pipe_read != -1)
	{
		close(exp->shell->prev_pipe_read);
		exp->shell->prev_pipe_read = -1;
	}
	if (cmd->next)
	{
		exp->shell->prev_pipe_read = cmd->pipe[0];
		close(cmd->pipe[1]);
	}
	(*i)++;
}

void	handel_loop_execute(t_command *cmds, t_expand *exp, int *i)
{
	t_command	*cmd;

	cmd = cmds;
	while (cmd)
	{
		if (!cmd->next && exp->shell->prev_pipe_read == -1
			&& ft_is_builtins(cmd, exp->builtins))
		{
			execute_builtin(cmd, exp, cmds);
			exit__status(exp->shell->exit_status, 0);
			break ;
		}
		handle_fork_execution(cmd, exp, cmds, i);
		cmd = cmd->next;
	}
}

int	execute(t_command *cmds, t_expand *exp)
{	
	int			count;
	int			i;

	i = 0;
	count = count_commands(cmds);
	if (!init_shell_exec_data(exp, count))
		return (0);
	if (!prepare_all_heredocs(cmds, exp))
	{
		write(2, "Error : open heredoc\n", 21);
		cleanup_heredocs(exp->shell);
		cleanup_all_heredoc_fds(cmds);
		return (0);
	}
	if (exp->shell->exit_status == 130)
	{
		cleanup_all_heredoc_fds(cmds);
		return (exit__status(exp->shell->exit_status, 0),
			cleanup_heredocs(exp->shell), 0);
	}
	handel_loop_execute(cmds, exp, &i);
	cleanup_all_heredoc_fds(cmds);
	return (
		wait_and_cleanup(cmds, &exp->shell->prev_pipe_read, exp->shell, i), 1);
}
