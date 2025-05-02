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

#include "parsing.h"

int	ft_is_env_var(char *var)
{
	int	i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$')	//*	if n is equal 0 must expand, if doesn't mustn't expand
			return (1);
		i++;
	}
	return (0);
}

int	ft_count_length(char *var, char *value)
{
	int	i;
	int len;

	len = 0;
	i = 0;
	while (var[i] && var[i] != '$')
	{
		len++;
		i++;
	}
	len += ft_strlen(value);
	return (len);
}

char	*ft_replace_it(char *var, t_env *env)
{
	int		i = 0;
	int		j;
	int		k = 0;
	char	*new = malloc(1000);
	t_env	*tmp = env;

	while (var[i])
	{
		if ((var[i] == '$' && var[i + 1] == '\"') || (var[i] == '$' && var[i + 1] == '\''))
			i++;
		if (var[i] == '\'')
		{
			i++;
			while (var[i] && var[i] != '\'')
				new[k++] = var[i++];
			if (var[i] == '\'')
				i++;
			if (!var[i])
				break;
		}
		else if (var[i] == '\"')
		{
			i++;
			while (var[i] && var[i] != '\"')
			{
				if (var[i] == '$' && var[i + 1] == '$')
					i += 2;
				else if (var[i] == '$' && var[i + 1] != '\"' && var[i + 1] != '\'')
				{
					i++;
					j = 0;
					while (var[i + j] && var[i + j] != '$' && var[i + j] != ' ' && var[i + j] != '\"' && var[i + j] != '\'')
						j++;
					while (env)
					{
						if (ft_strncmp(var + i, env->key, j))
							break;
						env = env->next;
					}
					i += j;
					j = 0;
					while (env && env->value[j])
						new[k++] = env->value[j++];
					env = tmp;
				}
				else
					new[k++] = var[i++];
			}
			if (var[i] == '\"')
				i++;
		}
		else
		{
			if (var[i] == '$' && var[i + 1] == '$')
				i += 2;
			else if (var[i] == '$')
			{
				i++;
				j = 0;
				while (var[i + j] && var[i + j] != '$' && var[i + j] != ' ' && var[i + j] != '\"' && var[i + j] != '\'')
					j++;
				while (env)
				{
					if (ft_strncmp(var + i, env->key, j))
						break;
					env = env->next;
				}
				i += j;
				j = 0;
				while (env && env->value[j])
					new[k++] = env->value[j++];
				env = tmp;
			}
			else
				new[k++] = var[i++];
		}
	}
	new[k] = '\0';
	free(var);
	return (new);
}

int	ft_expanding(t_command *cmd, t_env *env)
{
	int	i;

	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (ft_is_env_var(cmd->content[i]))
			{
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
