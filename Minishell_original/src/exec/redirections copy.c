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

char	*generate_heredoc_filename(int index)
{
	char	*pid_str;
	char	*index_str;
	char	*filename;

	pid_str = ft_itoa(getpid());
	index_str = ft_itoa(index);
	if (!pid_str || !index_str)
	{
		free(pid_str);
		free(index_str);
		return (NULL);
	}
	filename = ft_strjoin("./tmp/heredoc_", pid_str);
	free(pid_str);
	if (!filename)
	{
		free(index_str);
		return (NULL);
	}
	pid_str = ft_strjoin(filename, index_str);
	free(filename);
	free(index_str);
	return (pid_str);
}

int	open_redirection_file(t_redir *redir, t_command *cmd, t_expand *exp)
{
	int		fd;
	char	*filename;
	char	*heredoc_path;
	t_list 	*new_node;

	filename = ft_strdup(redir->file);
	if (!filename)
		return (0);
	if (redir->type == REDIR_IN)
		fd = open(filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
	{
		printf("{%s}\n", filename);
		heredoc_path = generate_heredoc_filename(exp->shell->heredoc_count++);
		if (!heredoc_path)
			return (free(filename), -1);
		new_node = ft_listnew_herdoc(heredoc_path);
		if (!new_node)
			return (free(filename), free(heredoc_path), -1);
		ft_lstadd_back_heredoc(&exp->shell->heredoc_files, new_node);
		handle_heredoc(filename, heredoc_path, cmd, exp);
		fd = open(heredoc_path, O_RDONLY);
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

void	cleanup_heredocs(t_shell *shell)
{
	t_list	*current;
	t_list	*next;

	current = shell->heredoc_files;
	while (current)
	{
		next = current->next;
		unlink((char *)current->content);
		free(current->content);
		free(current);
		current = next;
	}
	shell->heredoc_files = NULL;
}

int has_later_input_redir(t_redir *lst)
{
    while (lst)
    {
        t_redir *r = lst;
        if (r->type == REDIR_IN || r->type == REDIR_HEREDOC)
            return 1;
        lst = lst->next;
    }
    return 0;
}


void	handle_redirections(t_command *cmd, t_expand *exp)
{
	t_redir	*redir;
	int		i;
	int		fd;
	t_list *tmp;

    // redir = cmd->redirs;
	// while (redir)
	// {
	// 	fd = open_redirection_file(redir, cmd, exp);
	// 	if (fd < 0)
	// 	{
	// 		perror("open");
	// 		exit(EXIT_FAILURE);
	// 	}
	// 	 if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
	// 	{
	// 		if (redir->next == NULL || !has_later_input_redir(redir->next))
	// 		{
	// 			dup2(fd, STDIN_FILENO);
	// 		}
	// 	}
	// 	// close(fd);
    //     if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
    //     	set_redirection(&cmd->fd_in, STDIN_FILENO, fd);
    //     else
    //         set_redirection(&cmd->fd_out, STDOUT_FILENO, fd);
	// 	redir = redir->next;
	// }
	int last_input = -1;
	int last_output = -1;

	redir = cmd->redirs;
	while (redir)
	{
		int fd = open_redirection_file(redir, cmd, exp);
		if (fd < 0)
		{
			perror("open");
			exit(EXIT_FAILURE);
		}

		if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
		{
			if (last_input != -1)
				close(last_input);
			last_input = fd;
		}
		else
		{
			if (last_output != -1)
				close(last_output);
			last_output = fd;
		}

		redir = redir->next;
	}

	// apply dup2 only once
	if (last_input != -1)
		dup2(last_input, STDIN_FILENO);
	if (last_output != -1)
		dup2(last_output, STDOUT_FILENO);
}

