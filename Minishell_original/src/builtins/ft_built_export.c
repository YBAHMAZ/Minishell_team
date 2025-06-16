/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:07:05 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/16 22:02:22 by ybahmaz          ###   ########.fr       */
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

//int	export_for_spec(t_expand *exp, t_command *cmds, int *j)
//{
//	t_spec	*spec;
//	int		i;

//	spec = exp->spec;
//	while (spec)
//	{
//		i = 0;
//		while (spec->str_spec[i])
//		{
//			if (!is_valid(spec->str_spec[i]))
//				ft_print_error('v');
//			else if (!add_variables_in_env(spec->str_spec[i], exp->env))
//				return (0);
//			i++;
//		}
//		spec = spec->next;
//		(*j)++;
//	}
//	return (1);
//}

int	after_arg_export(char **args, t_command *cmds, t_expand *exp, int n)
{
	int		i;
	int		j;
	int		state;
	t_new	*spec;

	(void)cmds;
	spec = exp->new_spec;
	j = 0;
	state = 0;
	if (ft_strcmp(args[0], "export") && n)
	{
		//if (!export_for_spec(exp, cmds, &j))
		//	return (127);
		i = 1 + j;
		while (args[i])
		{
			if (!args[i][0])
			{
				i++;
				continue ;
			}
			else if (!is_valid(args[i]))
			{
				state = 1;
				ft_print_error('v');
			}
			else if (!add_variables_in_env(args[i], exp, i))
				return (127);
			i++;
		}
	}
	// printf("state is : %d\n", state);
	if (spec)
		free_spec(spec);
	return (state);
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
