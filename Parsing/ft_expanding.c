/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/25 14:19:03 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_is_env_var(char *var, int n)
{
	int	i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$' && !n)	//*	if n is equal 0 must expand, if doesn't mustn't expand
			return (1);
		i++;
	}
	return (0);
}

int	ft_count_length(char *var, t_env *env)
{
	int	i;
	int len;
	int	j;

	len = 0;
	i = 0;
	while (var[i])
	{
		if (var[i] == '\'' || var[i] == '\"')
			len++;
		i++;
	}
	i = 0;
}

char	*ft_replace_it(char *var, t_env *env)
{
	int	i;
	int	j;

	i = 0;
	while (var[i] && (var[i] == '\'' || var[i] == '\"' || var[i] == '$'))
		i++;
	j = 0;
	while (var[i + j] && var[i + j] != '\'' && var[i + j] != '\"')
		j++;
	
	while (env)
	{
		if (ft_strncmp(var + i + 1, env->key, j))
		env = env->next;
	}
	
	return (NULL);
}

int	ft_expanding(t_command *cmd, t_env *env, int n)
{
	int	i;

	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (ft_is_env_var(cmd->content[i], n))
			{
				printf("------------------> %s\n", cmd->content[i]);
				cmd->content[i] = ft_replace_it(cmd->content[i], env);
				if (!cmd->content[i])
					return (1);
			}
			i++;	
		}
		cmd = cmd->next;
	}
	return (1);
}
