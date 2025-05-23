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

void handle_heredoc(char *delimiter, char *name_file, t_command *cmd, t_expand *exp)
{
	int		fd;
	char	*line;

	fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		printf("file is : %s\n", name_file);
		perror("heredoc ");
		// do hear shell exit status;
	}

	printf("---> [%s, %d]\n", delimiter, fd);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			printf("warning: heredoc delimited by end-of-file\n");
			break ;
		}
		if (ft_strcmp(line, delimiter))
		{
			free(line);
			break ;
		}
	}
	// while (1)
	// {
	// 	line = readline("> ");
	// 	if (!line)
	// 	{
	// 		printf("warning: heredoc delimited by end-of-file\n");
	// 		break ;
	// 	}
	// 	if (strcmp(line, delimiter) == 0)
	// 	{
	// 		free(line);
	// 		break ;
	// 	}
	// 	if (!is_contain_quote(exp->delimiter))
	// 	{
	// 		if (!ft_expanding(cmd, exp, 1, &line))
	// 		{
	// 			free(line);
	// 			break ;	//!________LEAK_________
	// 		}
	// 	}
	// 	write(fd, line, strlen(line));
	// 	write(fd, "\n", 1);
	// 	free(line);
	// }
	close(fd);
}
