/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_help.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 18:50:58 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/17 17:30:18 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	cleanup_all_heredoc_fds(t_command *cmds)
{
	t_command	*cmd;
	t_redir		*redir;

	cmd = cmds;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == REDIR_HEREDOC)
			{
				if (redir->fd_read != -1)
				{
					close(redir->fd_read);
					redir->fd_read = -1;
				}
				if (redir->fd_write != -1)
					(close(redir->fd_write), redir->fd_write = -1);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
}
