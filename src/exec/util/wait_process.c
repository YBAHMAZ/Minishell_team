/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait_process.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:11:49 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/22 20:26:12 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static void	handle_signal_exit_status(int status, t_shell *shell)
{
	int	sig;

	sig = WTERMSIG(status);
	if (sig == SIGINT)
	{
		if (shell->exit_status != 130)
			write(1, "\n", 1);
	}
	else if (sig == SIGQUIT)
	{
		if (shell->exit_status != 131)
			write(1, "Quit\n", 5);
	}
	shell->exit_status = 128 + sig;
	exit__status(shell->exit_status, 0);
}

static void	handle_exit_status(int status, t_shell *shell)
{
	if (WIFSIGNALED(status))
		handle_signal_exit_status(status, shell);
	else if (WIFEXITED(status))
	{
		shell->exit_status = WEXITSTATUS(status);
		exit__status(shell->exit_status, 0);
	}
}

static void	wait_for_child(int i, t_shell *shell)
{
	int		status;
	pid_t	pid;

	if (shell->pid[i] <= 0)
		return ;
	pid = waitpid(shell->pid[i], &status, 0);
	if (pid == -1)
	{
		perror("waitpid");
		return ;
	}
	handle_exit_status(status, shell);
}

void	wait_and_cleanup(t_command *cmds, int *prev_pipe_read,
	t_shell *shell, int count)
{
	int	i;

	(void)cmds;
	i = 0;
	while (i < shell->nb_pids && count != 0)
	{
		wait_for_child(i, shell);
		i++;
	}
	if (*prev_pipe_read != -1)
	{
		close(*prev_pipe_read);
		*prev_pipe_read = -1;
	}
	cleanup_heredocs(shell);
	shell->nb_pids = 0;
}
