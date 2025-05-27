/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:14:54 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/12 23:36:37 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void sigint_heredoc(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	exit(130);
}

void	handle_heredoc(char *delimiter, char *name_file, t_command *cmd,
			t_expand *exp)
{
	int		fd;
	char	*line;
	void	(*original_sigint)(int);

	fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("minishell: heredoc");
		exp->shell->exit_status = 1;
		exit__status(exp->shell->exit_status, 0);
		return ;
	}
	original_sigint = signal(SIGINT, sigint_heredoc);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			printf("minishell: warning: heredoc delimited by end-of-file\n");
			break ;
		}
		if (ft_strcmp(line, delimiter))
		{
			free(line);
			break ;
		}
		if (!is_contain_quote(exp->delimiter))
		{
			if (!ft_expanding(cmd, exp, 1, &line))
			{
				free(line);
				break ;
			}
		}
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	close(fd);
	signal(SIGINT, original_sigint);
}

