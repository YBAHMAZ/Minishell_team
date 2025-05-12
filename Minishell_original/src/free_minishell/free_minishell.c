/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_minishell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 15:06:30 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/03 15:15:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

/*

code for free

*/

void free_redirs(t_redir *redir)
{
	t_redir *tmp;
	while (redir)
	{
		tmp = redir->next;
		free(redir->file);
		free(redir);
		redir = tmp;
	}
}

void free_command_list(t_command *cmd)
{
	t_command *tmp;
	int i = 0;
	while (cmd)
	{
		tmp = cmd->next;

		// Free args
		if (cmd->args)
		{
			i = 0;
			while (cmd->args[i])
			{
				free(cmd->args[i]);
				i++;
			}
			free(cmd->args);
		}
		free_redirs(cmd->redirs);
		free(cmd);
		cmd = tmp;
	}
}

void free_shell(t_shell *shell)
{
	int i = 0;
	if (!shell)
		return;
	// if (shell->env)
	// {
	// 	for (int i = 0; shell->env[i]; i++)
	// 		free(shell->env[i]);
	// 	free(shell->env);
	// }
	if (shell->path)
	{
		i = 0;
		while  (shell->path[i])
		{
			free(shell->path[i]);
			i++;
		}
		free(shell->path);
	}
}

void free_builtins(t_init_builtins *builtins)
{
	t_init_builtins *tmp;
	while (builtins)
	{
		tmp = builtins->next;
		// free(builtins->name);
		free(builtins);
		builtins = tmp;
	}
}

// -------------------------------------- end 