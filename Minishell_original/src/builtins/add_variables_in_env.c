/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_variables_in_env.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 14:26:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/16 22:14:35 by ybahmaz          ###   ########.fr       */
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

int	check_in_environment(t_expand *exp, char *args, int i, int index)
{
	t_env	*head;

	head = exp->env;
	while (head)
	{
		if (ft_strncmp(args, head->key, i) && exp->add)
		{
			if (join_values(head, i, args) == 5)
				return (head = head, 5);
			else
				return (head = head, 1);
		}
		else if (ft_strncmp(args, head->key, i))
		{
			if (!args[i])
				return (1);
			free(head->value);
				printf("he is %d\n", index);
			
			if (exp->new_spec && index == exp->new_spec->index)
			{
				// printf("he is %d\n", index);
				head->value = ft_strdup(exp->new_spec->str_spec);
				exp->new_spec = exp->new_spec->next;
			}
			else
			{	
				i++;
				head->value = ft_strdup(args + i);
			}
			if (!head->value)
				return (head = head, 5);
			return (head = head, 1);
		}
		head = head->next;
	}
	return (0);
}

int	ft_is_same_key(char *args, t_expand *exp, int index)
{
	int		i;
	int		num;

	i = 0;
	while (args[i] && args[i] != '=')
	{
		if (args[i] == '+' && args[i + 1] == '=')
		{
			exp->add = 1;
			break ;
		}
		else
			i++;
	}
	num = check_in_environment(exp, args, i, index);
	if (num == 5)
		return (5);
	else if (num == 1)
		return (1);
	return (0);
}

int	add_variables_in_env(char *args, t_expand *exp, int index)
{
	int	num;

	num = ft_is_same_key(args, exp, index);
	if (!num)
	{
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(args)))
			return (ft_lstclear_env(&exp->env), 0);
	}
	else if (num == 5)
		return (0);
	return (1);
}
