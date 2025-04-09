/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 10:27:23 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/09 11:04:00 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../include/executor.h"

void execute_command(char **argv, char **envp)
{
	pid_t pid = fork();
	if (pid == 0)
	{
		if (execve(argv[0], argv, envp) == -1)
			perror("execve");
		exit(EXIT_FAILURE);
	}
	else
		waitpid(pid, NULL, 0);
}

