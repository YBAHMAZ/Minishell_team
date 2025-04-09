/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 10:20:54 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/09 11:03:45 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "./include/minishell.h"
#include "./include/executor.h"

int	main(int argc, char **argv, char **envp)
{
	char	*line;

	while (1)
	{
		line = readline("\001\033[0;32m\002minishell$ \001\033[0m\002");
		if (!line)
			break;
		add_history(line);
		// char *cmd[] = { "/bin/ls", "-l", "-a", NULL };
		char *cmd[] = { "/usr/bin/awk", "{print $1}", "README.md", NULL };
		execute_command(cmd, envp);
		printf("You entered: %s\n", line);
		free(line);
	}
	return (0);
}


