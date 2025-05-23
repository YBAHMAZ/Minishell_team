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

// int	is_contains(char *file)
// {
// 	int	i;

// 	i = -1;
// 	while (file[++i])
// 	{
// 		if (file[i] == ' ' || file[i] == '\t')
// 			return (1);
// 	}
// 	return (0);
// }

int	open_redirection_file(t_redir *redir, int index, t_command *cmd, t_expand *exp)
{
	int		fd;
	char	*filename;
	char	*tmp_num;
	char	*heredoc_path;

	filename = ft_strdup(redir->file);
	if (!filename)
		return (0);
	if (redir->type == REDIR_IN)
		fd = open(filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
	{
		tmp_num = ft_itoa(index);
		heredoc_path = ft_strjoin("/tmp/heredoc_tmp", tmp_num);
		handle_heredoc(filename, heredoc_path, cmd, exp);
		fd = open(heredoc_path, O_RDONLY);
		free(tmp_num);
		free(heredoc_path);
	}
	else if (redir->type == REDIR_OUT)
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == REDIR_APPEND)
		fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		fd = -1;
	return (free(filename), fd);
}

void	set_redirection(int *cmd_fd, int std_fd, int new_fd)
{
	if (*cmd_fd != std_fd)
		close(*cmd_fd);
	*cmd_fd = new_fd;
	dup2(new_fd, std_fd);
}


void	handle_redirections(t_command *cmd, t_expand *exp)
{
	t_redir	*redir;
	int		i;
	int		fd;

    redir = cmd->redirs;
    i = 0;
	while (redir)
	{
		fd = open_redirection_file(redir, i, cmd, exp);
		if (fd < 0)
		{
			perror("open");
			exit(EXIT_FAILURE);
		}
        if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
        	set_redirection(&cmd->fd_in, STDIN_FILENO, fd);
        else
            set_redirection(&cmd->fd_out, STDOUT_FILENO, fd);
		redir = redir->next;
		i++;
	}
}

