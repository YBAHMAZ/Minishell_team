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

// int heredoc_interrupted(int value, int set)
// {
// 	static int interrupted = 0;
// 	if (set)
// 		interrupted = value;
// 	return interrupted;
// }

// void sigint_heredoc(int sig)
// {
// 	(void)sig;
// 	write(1, "\n", 1);
// 	heredoc_interrupted(1, 1);
// }

// void	handle_heredoc(char *delimiter, char *name_file, t_command *cmd,
// 			t_expand *exp)
// {
// 	int		fd;
// 	char	*line;
// 	void	(*original_sigint)(int);

// 	heredoc_interrupted(0, 1);

// 	fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 	if (fd < 0)
// 	{
// 		perror("minishell: heredoc");
// 		exp->shell->exit_status = 1;
// 		exit__status(exp->shell->exit_status, 0);
// 		return ;
// 	}

// 	original_sigint = signal(SIGINT, sigint_heredoc);

// 	while (1)
// 	{
// 		line = readline("> ");
// 		if (!line)
// 		{
// 			printf("minishell: warning: heredoc delimited by end-of-file\n");
// 			break ;
// 		}

// 		// if (heredoc_interrupted(0, 0))
// 		// {
// 		// 	free(line);
// 		// 	break ;
// 		// }

// 		if (ft_strcmp(line, delimiter) == 0) 
// 		{
// 			free(line);
// 			break ;
// 		}

// 		if (!is_contain_quote(delimiter))
// 		{
// 			if (!ft_expanding(cmd, exp, 1, &line))
// 			{
// 				free(line);
// 				break ;
// 			}
// 		}

// 		write(fd, line, ft_strlen(line));
// 		write(fd, "\n", 1);
// 		free(line);
// 	}

// 	close(fd);

// 	signal(SIGINT, original_sigint);

// }













int handel_ctl(int status, int flag)
{
	static int i = 0;
	if (flag == 0)
		i = status;
	if (flag == 1)
		return i;
	return status;
}

void sigint_heredoc(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	handel_ctl(1, 0);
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
		if (handel_ctl(0, 1))
		{
			free(line);
			break;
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

