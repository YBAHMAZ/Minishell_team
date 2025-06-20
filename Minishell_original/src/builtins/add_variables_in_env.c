/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_variables_in_env.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 14:26:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/20 10:02:29 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	join_values(t_env *env, int i, char *args)
{
	char	*tmp_value;

	i += 2;
	tmp_value = ft_strjoin(env->value, args + i);
	if (!tmp_value)
		return (5);
	free(env->value);
	env->value = tmp_value;
	return (1);
}

int	check_in_environment(t_env *env, char *args, int n, int i)
{
	t_env	*head;

	head = env;
	while (env)
	{
		if (ft_strcmp(env->key, "PATH") && env->show == 0)
			env->show = 1;
		if (ft_strncmp(args, env->key, i) && n)
		{
			if (join_values(env, i, args) == 5)
				return (env = head, 5);
			else
				return (env = head, 1);
		}
		else if (ft_strncmp(args, env->key, i))
		{
			if (!args[i])
				return (1);
			(free(env->value), i++, env->value = ft_strdup(args + i));
			if (!env->value)
				return (env = head, 5);
			return (env = head, 1);
		}
		env = env->next;
	}
	return (env = head, 0);
}

int	ft_is_same_key(char *args, t_env *env)
{
	int		i;
	int		n;
	int		num;

	i = 0;
	n = 0;
	while (args[i] && args[i] != '=')
	{
		if (args[i] == '+' && args[i + 1] == '=')
		{
			n = 1;
			break ;
		}
		else
			i++;
	}
	num = check_in_environment(env, args, n, i);
	if (num == 5)
		return (5);
	else if (num == 1)
		return (1);
	return (0);
}

int	add_variables_in_env(char *args, t_env *env)
{
	int	num;

	num = ft_is_same_key(args, env);
	if (!num)
	{
		if (!ft_lstadd_back_env(&env, ft_lstnew_env(args, 1)))
			return (ft_lstclear_env(&env), 0);
	}
	else if (num == 5)
		return (0);
	return (1);
}
