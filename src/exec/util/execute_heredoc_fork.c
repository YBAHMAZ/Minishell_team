/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_heredoc_fork.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:32:58 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/23 18:33:51 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	cheak_heredoc(t_shell *shell, int code)
{
	if (code == 130)
	{
		shell->stop_heredoc = 1;
	}
}

void	clean_fork_herdoc(
	t_command *cmds, t_expand *exp, int code
)
{
	cleanup_heredocs(exp->shell);
	free_command_list(&cmds, exp);
	free(exp->heredoc_path);
	free(exp->filename);
	ft_free_expand(exp);
	rl_clear_history();
	exit(code);
}

void	execute_heredoc_fork(t_command *cmds, t_command *cmd,
	t_expand *exp, t_redir *redir)
{
	t_command	*tmp;
	int			code;
	t_redir		*redirs;

	code = handle_heredoc(cmd, exp, redir->fd_write);
	close(redir->fd_write);
	redir->fd_write = -1;
	tmp = cmds;
	while (tmp)
	{
		redirs = tmp->redirs;
		while (redirs)
		{
			if (redirs->type == REDIR_HEREDOC)
			{
				if (redirs->fd_read != -1)
					(close(redirs->fd_read), redirs->fd_read = -1);
			}
			redirs = redirs->next;
		}
		tmp = tmp->next;
	}
	clean_fork_herdoc(cmds, exp, code);
}
