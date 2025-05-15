/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_builtins.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:17:47 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 18:29:51 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char *basename(char *path)
{
    if (!path)
        return NULL;
    char *slash = strrchr(path, '/');
    if (slash)
        return slash + 1;
    return path;
}

int ft_is_builtins(t_command *cmd, t_init_builtins *builtins)
{
    if (!cmd->args || !cmd->args[0])
        return 0;
	t_init_builtins *cur = builtins;
	// printf("NULL HEAR {%s}\n", cmd->args[0]);
	// return 0;
    char *cmd_name = basename(cmd->args[0]);
	while (cur)
	{
		if (strcmp(cmd_name, cur->name) == 0)
		{
			return 1; 
		}
		cur = cur->next;
	}
	return 0;
}

int handle_builtins(t_command *cmd, t_shell *shell, t_init_builtins *builtins, t_expand *exp)
{
	t_init_builtins *cur;
	char *cmd_name;
	int status;

    if (!cmd->args || !cmd->args[0])
        return 0;
	cur = builtins;
    cmd_name = basename(cmd->args[0]);
	while (cur)
	{
		if (strcmp(cmd_name, cur->name) == 0)
		{
			status = cur->func(cmd->args, shell, exp);
			shell->exit_status = status;
			return (1);
		}
		cur = cur->next;
	}
	return 0;
}
