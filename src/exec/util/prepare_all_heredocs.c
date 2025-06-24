/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_all_heredocs.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:10:11 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/24 16:47:53 by hkhairi          ###   ########.fr       */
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
	if (fd_read < 0)
		return (close(fd_write), -1);
	redir->fd_read = fd_read;
	redir->fd_write = fd_write;
	return (1);
}

int	handle_heredoc_fork(
	t_command *cmds, t_command *cmd, t_expand *exp, t_redir *redir)
{
	pid_t		pid;
	int			status;
	int			code;

	pid = fork();
	if (pid == 0)
		(close(redir->fd_read),
			signal(SIGINT, SIG_DFL), signal(SIGQUIT, SIG_DFL),
			execute_heredoc_fork(cmds, cmd, exp, redir));
	if (pid < 0)
		return (perror("fork"), free(exp->heredoc_path),
			free(exp->filename), -1);
	close(redir->fd_write);
	redir->fd_write = -1;
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
		return (exp->shell->exit_status = 128 + WTERMSIG(status), -1);
	if (WIFEXITED(status))
	{
		code = WEXITSTATUS(status);
		cheak_heredoc(exp->shell, code);
		return (exp->shell->exit_status = code, exp->shell->exit_status);
	}
	return (0);
}

static int	process_single_heredoc(t_command *cmds, t_command *cmd,
		t_redir *redir, t_expand *exp)
{
	t_list	*new_node;

	exp->filename = ft_strdup(redir->file);
	if (!exp->filename)
		return (ft_print_error_command('k', "Erorr : alocation\n", NULL), -1);
	exp->heredoc_path = generate_heredoc_filename(exp->shell->heredoc_count++);
	if (!exp->heredoc_path)
		return (free(exp->filename), -1);
	new_node = ft_listnew_herdoc(exp->heredoc_path);
	if (!new_node)
		return (free(exp->filename), free(exp->heredoc_path), -1);
	ft_lstadd_back_heredoc(&exp->shell->heredoc_files, new_node);
	if (create_heredoc_file(redir, exp->heredoc_path) < 0)
		return (free(exp->filename), free(exp->heredoc_path), -1);
	if (handle_heredoc_fork(cmds, cmd, exp, redir) < 0)
	{
		free(exp->filename);
		free(exp->heredoc_path);
		return (-1);
	}
	free(exp->filename);
	free(exp->heredoc_path);
	exp->filename = NULL;
	exp->heredoc_path = NULL;
	return (1);
}

int	prepare_all_heredocs(t_command *cmds, t_expand *exp)
{
	t_command	*cmd;
	t_redir		*redir;

	cmd = cmds;
	while (cmd && !exp->shell->stop_heredoc)
	{
		redir = cmd->redirs;
		while (redir && !exp->shell->stop_heredoc)
		{
			if (redir->type == REDIR_HEREDOC)
			{
				if (process_single_heredoc(cmds, cmd, redir, exp) < 0)
					return (0);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
