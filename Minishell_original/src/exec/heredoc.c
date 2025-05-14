/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:14:54 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 14:46:19 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void handle_heredoc(char *delimiter, char *name_file, t_command *cmd, t_expand *exp)
{
	// int fd = open("/home/hkhairi/Desktop/new/tmp/.heredoc_tmp", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	int fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		printf("file is : %s\n",name_file);
		perror("heredoc ");
		exit(EXIT_FAILURE);
	}

	while (1)
	{
		char *line = readline("> ");
		if (!line)
		{
			printf("warning: heredoc delimited by end-of-file\n");
			break;
		}
		if (strcmp(line, delimiter) == 0)
		{
			free(line);
			break;
		}
		if (!ft_expanding(NULL, exp, 1, &line))
			break ;	//!________LEAK_________
		write(fd, line, strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	close(fd);
}


