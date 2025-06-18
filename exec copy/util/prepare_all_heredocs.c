/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_all_heredocs.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:10:11 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/16 14:36:03 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	create_heredoc_file(t_redir *redir, char *heredoc_path)
{
	int	fd_write;
	int	fd_read;

	redir->fd_read = -1;
	redir->fd_write = -1;
	fd_write = open(heredoc_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd_write < 0)
		return (-1);
	fd_read = open(heredoc_path, O_RDONLY);
	printf("fd from creat : %d\n", fd_read);
	if (fd_read < 0)
		return (close(fd_write), -1);
	redir->fd_read = fd_read;
	redir->fd_write = fd_write;
	return (0);
}

int	handle_heredoc_fork(
	t_command *cmd, t_expand *exp, char *filename,
	char *heredoc_path)
{
	pid_t	pid;
	int		status;
	int		code;

	pid = fork();
	if (pid == 0)
	{
		close(cmd->redirs->fd_read);
		(signal(SIGINT, SIG_DFL), signal(SIGQUIT, SIG_DFL));
		code = handle_heredoc(filename,
				cmd, exp, cmd->redirs->fd_write);
		(close(cmd->redirs->fd_write), free(heredoc_path),
			free(filename), exit(code));
	}
	if (pid < 0)
		return (perror("fork"), free(heredoc_path), free(filename), -1);
	close(cmd->redirs->fd_write);
	cmd->redirs->fd_write = -1;
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
		return (exp->shell->exit_status = 128 + WTERMSIG(status), -1);
	if (WIFEXITED(status))
	{
		code = WEXITSTATUS(status);
		if (code != 0)
			return (exp->shell->exit_status = code, -1);
	}
	return (0);
}

static int	process_single_heredoc(t_command *cmd,
		t_redir *redir, t_expand *exp)
{
	char	*filename;
	char	*heredoc_path;
	t_list	*new_node;

	filename = ft_strdup(redir->file);
	if (!filename)
		return (-1);
	heredoc_path = generate_heredoc_filename(exp->shell->heredoc_count++);
	if (!heredoc_path)
		return (free(filename), -1);
	new_node = ft_listnew_herdoc(heredoc_path);
	if (!new_node)
		return (free(filename), free(heredoc_path), -1);
	ft_lstadd_back_heredoc(&exp->shell->heredoc_files, new_node);
	if (create_heredoc_file(redir, heredoc_path) < 0)
		return (free(filename), free(heredoc_path), -1);
	if (handle_heredoc_fork(cmd, exp, filename, heredoc_path) < 0)
		return (-1);
	free(filename);
	free(heredoc_path);
	return (0);
}

int	prepare_all_heredocs(t_command *cmds, t_expand *exp)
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
				if (process_single_heredoc(cmd, redir, exp) < 0)
					return (0);
				// close(redir->fd_read);
				// close(redir->fd_write);
				// redir->fd_write = -1;
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
//cleanup_all_heredoc_fds(cmds);