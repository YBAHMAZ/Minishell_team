/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:07:05 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/22 10:18:21 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../minishell.h"

void	print_env_var(t_env *env)
{
	while (env)
	{
		printf("declare -x %s", env->key);
		if (env->value)
			printf("=\"%s\"", env->value);
		printf("\n");
		env = env->next;
	}
}

int	ft_is_same_key(char *args, t_env *env)
{
	int		i;
	t_env	*head;
	int		n;

	head = env;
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
	while (env)
	{
		if (ft_strncmp(args, env->key, i) && n)
		{
			i += 2;
			env->value = ft_strjoin(env->value, args + i);
			if (!env->value)
				return (0);
			return (env = head, 1);
		}
		else if (ft_strncmp(args, env->key, i))
		{
			if (!args[i])
				return (1);
			i++;
			(free(env->value), env->value = ft_strdup(args + i));
			return (env = head, 1);
		}
		env = env->next;
	}
	return (env = head, 0);
}

int	add_variables_in_env(char *args, t_env *env)
{
	if (!ft_is_same_key(args, env))
	{
		if (!ft_lstadd_back_env(&env, ft_lstnew_env(args)))
			return (ft_lstclear_env(&env), 0);
	}
	return (1);
}

int	is_valid(char *args)
{
	int	i;

	i = 0;
	if (ft_is_digit(args[0]) || args[0] == '+' || args[0] == '=')
		return (0);
	while (args[i] && args[i] != '=')
	{
		if ((args[i] == '+' && args[i + 1] == '=') || args[i] == '_')
			i++;
		else if (!ft_is_alpha(args[i]) && !ft_is_digit(args[i]))
			return (0);
		else
			i++;
	}
	return (1);
}

int	ft_built_export(char **args, t_shell *shell , t_expand *exp, t_command *cmds)
{
	int	i;

	i = 1;
	if (ft_strcmp(args[0], "export") && !args[1])
		print_env_var(exp->env);
	else if (ft_strcmp(args[0], "export"))
	{
		while (args[i])
		{
			if (!is_valid(args[i]))
				ft_print_error('v');
			else if (!add_variables_in_env(args[i], exp->env))
				return (0);
			i++;
		}
	}
	return (1);
}
