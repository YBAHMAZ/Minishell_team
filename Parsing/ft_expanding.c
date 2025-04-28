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

// char	*ft_replace_it(char *var, t_env *env)
// {
// 	int	i;
// 	int	j;
// 	int	k;
// 	char	*new;

// 	i = 0;
// 	while (var[i] && var[i] != '$')
// 		i++;
// 	if (var[i] == '$')
// 		i++;
// 	j = 0;
// 	while (var[i + j] && var[i + j] != '\'' && var[i + j] != '\"')
// 		j++;
// 	while (env)
// 	{
// 		if (ft_strncmp(var + i, env->key, j))
// 			break;
// 		env = env->next;
// 	}
// 	if (!env)
// 		return (NULL);
// 	i += j;
// 	new = malloc(ft_count_length(var, env->value) + 1);
// 	if (!new)
// 		return (NULL);
// 	k = 0;
// 	while (var[k] && var[k] != '$')
// 	{
// 		new[k] = var[k];
// 		k++;
// 	}
// 	j = 0;
// 	while (env->value[j])
// 	{
// 		new[k] = env->value[j];
// 		k++;
// 		j++;
// 	}
// 	while (var[i])
// 	{
// 		new[k] = var[i];
// 		k++;
// 		i++;
// 	}
// 	new[k] = '\0';
// 	free(var);
// 	return (new);
// }

char	*ft_replace_it(char *var, t_env *env)
{
	int	i;
	int	j;
	int	k;
	char	*new = malloc(100);
	
	i = 0;
	k = 0;
	while (var[i])
	{
		while (var[i] && var[i] != '$')
		{
			new[k] = var[i];
			i++;
			k++;
		}
		if (var[i] == '$')
			i++;
		if (!var[i])
			break;
		j = 0;
		while (var[i + j] && var[i + j] != '$' && var[i + j] != '\"' && var[i + j] != '\'')
			j++;
		while (env)
		{
			if (ft_strncmp(var + i, env->key, j))
				break;
			env = env->next;
		}
		while (*env->value)
		{
			new[k++] = *env->value;
			env->value++;
		}
		i += j;
	}
	return (new[k] = '\0', free(var), new);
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
