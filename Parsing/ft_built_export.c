/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:07:05 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/08 11:12:15 by ybahmaz          ###   ########.fr       */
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

int	ft_is_same_key(char *content, t_env *env)
{
	int		i;
	t_env	*head;
	int		n;

	head = env;
	i = 0;
	n = 0;
	while (content[i] && content[i] != '=')
	{
		if (content[i] == '+' && content[i + 1] == '=')
		{
			printf("here\n");
			n = 1;
			break ;
		}
		else
			i++;
	}
	while (env)
	{
		if (ft_strncmp(content, env->key, i) && n)
		{
			printf("has entered\n");
			i += 2;
			env->value = ft_strjoin(env->value, content + i);
			if (!env->value)
				return (0);
			return (env = head, 1);
		}
		else if (ft_strncmp(content, env->key, i))
		{
			if (!content[i])
				return (1);
			i++;
			(free(env->value), env->value = ft_strdup(content + i));
			return (env = head, 1);
		}
		env = env->next;
	}
	return (env = head, 0);
}

int	add_variables_in_env(char **content, t_env *env)
{
	int	i;

	i = 0;
	while (content[i])
	{
		if (!ft_is_same_key(content[i], env))
		{
			if (!ft_lstadd_back_env(&env, ft_lstnew_env(content[i])))
				return (ft_lstclear_env(&env), 0);
		}
		i++;
	}
	return (1);
}

int	is_valid(char **content)
{
	int	i;
	int	j;

	i = 0;
	while (content[i])
	{
		if (ft_is_digit(content[i][0]))
			return (0);
		j = 0;
		while (content[i][j] && content[i][j] != '=')
		{
			if ((content[i][j] == '+' && content[i][j + 1] == '=')
				|| content[i][j] == '_')
				j++;
			else if (!ft_is_alpha(content[i][j]))
				return (0);
			else
				j++;
		}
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
		if (!is_valid(cmd->content + 1))
			return (ft_print_error('v'), 0);
		if (!add_variables_in_env(cmd->content + 1, env))
			return (0);
	}
	return (1);
}
