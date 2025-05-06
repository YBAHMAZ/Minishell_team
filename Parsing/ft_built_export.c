/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:07:05 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/06 16:15:49 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	print_env_var(t_env *env)
{
	while (env)
	{
		printf("declare -x %s=\"%s\"\n", env->key, env->value);
		env = env->next;
	}
}

int	add_variables_in_env(char **content, t_env *env)
{
	int	i;

	(void)env;
	i = 0;
	while (content[i])
	{
		if (!ft_lstadd_back_env(&env, ft_lstnew_env(content[i])))
			return (ft_lstclear_env(&env), 0);
		i++;
	}
	return (1);
}

int	ft_built_export(t_command *cmd, t_env *env)
{
	if (ft_strcmp(cmd->content[0], "export") && !cmd->content[1])
		print_env_var(env);
	else if (ft_strcmp(cmd->content[0], "export"))
	{
		
		if (!add_variables_in_env(cmd->content + 1, env))
			return (0);
	}
	return (1);
}
