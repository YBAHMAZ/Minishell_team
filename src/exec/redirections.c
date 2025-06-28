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
		perror(NULL);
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

static void	close_last(int *last_input, int *last_output)
{
	if (*last_input != -1)
		close(*last_input);
	if (*last_output != -1)
		close(*last_output);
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
		if (redir->is_aimbeg && (redir->type == REDIR_IN
				|| redir->type == REDIR_OUT || redir->type == REDIR_APPEND))
			return (close_last(&last_input, &last_output),
				ft_print_error_command('r', NULL, NULL), 1);
		fd = try_open_redirection(redir, cmd, exp);
		if (fd == 1 || fd == 0)
			return (fd);
		if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
			update_last_fd(&last_input, fd);
		else
			update_last_fd(&last_output, fd);
		redir = redir->next;
	}
	return (dup_and_close(last_input, STDIN_FILENO),
		dup_and_close(last_output, STDOUT_FILENO), -1);
}
