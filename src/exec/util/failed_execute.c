/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   failed_execute.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 15:39:53 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/24 16:33:03 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	error_pipe(t_expand *exp)
{
	perror("pipe");
	if (exp->shell->prev_pipe_read != -1)
	{
		close(exp->shell->prev_pipe_read);
		exp->shell->prev_pipe_read = -1;
	}
}

void	error_fork(t_command *cmd, t_expand *exp)
{
	perror("fork");
	if (cmd->next)
	{
		close(cmd->pipe[0]);
		close(cmd->pipe[1]);
		if (exp->shell->prev_pipe_read != -1)
		{
			close(exp->shell->prev_pipe_read);
			exp->shell->prev_pipe_read = -1;
		}
	}
}
