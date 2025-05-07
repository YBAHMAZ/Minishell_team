/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/26 18:21:00 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_is_env_var(char *var)
{
	int	i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

int	ft_expanding(t_command *cmd, t_env *env)
{
	int	i;

	(void)env;
	while (cmd)
	{
		i = 0;
		while (cmd->args[i])
		{
			if (ft_is_env_var(cmd->args[i]))
			{
				cmd->args[i] = ft_replace_it(cmd->args[i], env);
				if (!cmd->args[i])
					return (0);
			}
			i++;
		}
		cmd = cmd->next;
	}
	return (1);
}
