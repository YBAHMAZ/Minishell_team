/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:07:05 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/05 12:57:22 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	print_env_var(t_env *env)
{
	while (env)
	{
		if (ft_strcmp(env->key, "_"))
		{
			env = env->next;
			continue ;
		}	
		printf("declare -x %s", env->key);
		if (env->value)
			printf("=\"%s\"", env->value);
		printf("\n");
		env = env->next;
	}
}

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
		if (!ft_lstadd_back_env(&env, ft_lstnew_env(args)))
			return (ft_lstclear_env(&env), 0);
	}
	else if (num == 5)
		return (0);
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

int	export_for_spec(t_expand *exp, t_command *cmds, int *j)
{
	t_spec	*spec;
	int		i;

	spec = cmds->spec;
	while (spec)
	{
		i = 0;
		while (spec->str_spec[i])
		{
			if (!is_valid(spec->str_spec[i]))
				ft_print_error('v');
			else if (!add_variables_in_env(spec->str_spec[i], exp->env))
				return (0);
			i++;
		}
		spec = spec->next;
		(*j)++;
	}
	return (1);
}

int	after_arg_export(char **args, t_command *cmds, t_expand *exp, int n)
{
	int		i, j = 0;

	if (ft_strcmp(args[0], "export") && n)
	{
		if (!export_for_spec(exp, cmds, &j))
			return (127);
		i = 1 + j;
		while (args[i])
		{
			if (!args[i][0])
			{
				i++;
				continue ;
			}
			else if (!is_valid(args[i]))
				(ft_print_error('v'));
			else if (!add_variables_in_env(args[i], exp->env))
				return (127);
			i++;
		}
	}
	return (0);
}

int	ft_built_export(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	int		i;
	int		n;

	(void)shell;
	n = 0;
	if (ft_strcmp(args[0], "export") && !args[1])
		print_env_var(exp->env);
	else if (ft_strcmp(args[0], "export"))
	{
		i = 1;
		while (args[i])
		{
			if (args[i][0] == '\0')
				i++;
			else
			{
				n = 1;
				break ;
			}
		}
		if (!n)
			print_env_var(exp->env);
	}
	return (after_arg_export(args, cmds, exp, n));
}
