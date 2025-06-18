/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/15 20:38:09 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/17 20:42:55 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	free_redirs(t_redir *redir)
{
	t_redir	*tmp;

	while (redir)
	{
		tmp = redir->next;
		if (redir->type == REDIR_HEREDOC)
		{
			if (redir->fd_read != -1)
				close(redir->fd_read);
			if (redir->fd_write != -1)
				close(redir->fd_write);
		}
		free(redir->file);
		free(redir);
		redir = tmp;
	}
}

void	free_command_list(t_command **cmd, t_expand *exp)
{
	t_command	*tmp;
	t_command	*next;

					
	(void)exp;
	tmp = *cmd;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->args)
			ft_free_array(tmp->args);
		if (tmp->new_arg)
			ft_free_array(tmp->new_arg);
		if (tmp->full_path)
			free(tmp->full_path);
		if (tmp->redirs)
			free_redirs(tmp->redirs);
		free(tmp);
		tmp = next;
	}
	*cmd = NULL;
}
