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

int	ft_is_builtins(t_command *cmd, t_init_builtins *builtins)
{
	t_init_builtins	*cur;
	char			*cmd_name;

	if (!cmd->args || !cmd->args[0])
	{
		return (0);
	}
	cur = builtins;
	cmd_name = cmd->args[0];
	while (cur)
	{
		if (ft_strcmp(cmd_name, cur->name))
		{
			return (1);
		}
		cur = cur->next;
	}
	return (0);
}

int	handle_builtins(t_command *cmd,
		t_expand *exp, t_command *cmds)
{
	t_init_builtins	*cur;
	char			*cmd_name;
	int				status;

	if (!cmd->args || !cmd->args[0])
	{
		return (0);
	}
	cur = exp->builtins;
	cmd_name = cmd->args[0];
	while (cur)
	{
		if (ft_strcmp(cmd_name, cur->name))
		{
			status = cur->func(cmd->args, exp->shell, exp, cmds);
			exp->shell->exit_status = status;
			exit__status(status, 0);
			return (1);
		}
		cur = cur->next;
	}
	return (0);
}
