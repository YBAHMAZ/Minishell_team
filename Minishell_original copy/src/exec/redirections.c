/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:02:28 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 14:45:42 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	try_open_redirection(t_redir *redir, t_command *cmd, t_expand *exp)
{
	int	fd;

	fd = open_redirection_file(redir, cmd, exp);
	if (fd < 0)
	{
		perror("open");
		if (redir->type == REDIR_IN && exp->shell->prev_pipe_read != -1)
			return (0);
		return (1);
	}
	return (fd);
}

static void	update_last_fd(int *last_fd, int new_fd)
{
	if (*last_fd != -1)
		close(*last_fd);
	*last_fd = new_fd;
}

static void	dup_and_close(int fd, int std_fd)
{
	if (fd != -1)
	{
		dup2(fd, std_fd);
		close(fd);
	}
}

int	handle_redirections(t_command *cmd, t_expand *exp)
{
	t_redir	*redir;
	int		last_input;
	int		last_output;
	int		fd;

	redir = cmd->redirs;
	last_input = -1;
	last_output = -1;
	while (redir)
	{
		fd = try_open_redirection(redir, cmd, exp);
		if (fd == 1 || fd == 0)
			return (fd);
		if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
			update_last_fd(&last_input, fd);
		else
			update_last_fd(&last_output, fd);
		redir = redir->next;
	}
	dup_and_close(last_input, STDIN_FILENO);
	dup_and_close(last_output, STDOUT_FILENO);
	return (-1);
}
