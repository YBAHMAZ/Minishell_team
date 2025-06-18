/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections_help.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 21:49:44 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/16 16:56:43 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

char	*generate_heredoc_filename(int index)
{
	char	*index_str;
	char	*filename;

	index_str = ft_itoa(index);
	if (!index_str)
	{
		return (NULL);
	}
	filename = ft_strjoin("/tmp/heredoc_", index_str);
	if (!filename)
	{
		free(index_str);
		return (NULL);
	}
	free(index_str);
	return (filename);
}

int	open_redirection_file(t_redir *redir, t_command *cmd, t_expand *exp)
{
	int		fd;
	char	*filename;

	(void)cmd;
	(void)exp;
	filename = ft_strdup(redir->file);
	if (!filename)
		return (0);
	if (redir->type == REDIR_IN)
		fd = open(filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
	{
		fd = redir->fd_read;
		// printf("fd from redrction : %d\n", fd);
	}
	else if (redir->type == REDIR_OUT)
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == REDIR_APPEND)
		fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		fd = -1;
	return (free(filename), fd);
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
