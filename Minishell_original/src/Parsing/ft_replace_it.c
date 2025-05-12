/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_replace_it.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 10:55:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/12 17:59:16 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	ft_single_quote(t_expand *exp, char *var)
{
	exp->new[exp->k++] = var[exp->i++];
	while (var[exp->i] && var[exp->i] != '\'')
		exp->new[exp->k++] = var[exp->i++];
	if (var[exp->i] == '\'')
		exp->new[exp->k++] = var[exp->i++];
}

void	ft_get_env_value(t_expand *exp, char *var)
{
	int	j;
	int	l;

	exp->i++;
	j = 0;
	while (var[exp->i + j]
		&& (ft_is_alpha(var[exp->i + j]) || ft_is_digit(var[exp->i + j])))
		j++;
	while (exp->env)
	{
		if (ft_strncmp(var + exp->i, exp->env->key, j))
		{
			l = 0;
			while (exp->env->value[l])
			{
				if (exp->env->value[l] == '\"')
					exp->new[exp->k++] = 14;
				else if (exp->env->value[l] == '\'')
					exp->new[exp->k++] = 15;
				else
					exp->new[exp->k++] = exp->env->value[l];
				l++;
			}
			break ;
		}
		exp->env = exp->env->next;
	}
	printf("1- env->key = %s\nenv->value = %s\n", exp->env->key, exp->env->value);
	exp->env = exp->head;
	printf("2- env->key = %s\nenv->value = %s\n", exp->env->key, exp->env->value);
	exp->i += j;
}

void	ft_double_quote(t_expand *exp, char *var)
{
	exp->new[exp->k++] = var[exp->i++];
	while (var[exp->i] && var[exp->i] != '\"')
	{
		if (var[exp->i] == '$'
			&& (var[exp->i + 1] == '$' || ft_is_digit(var[exp->i + 1])))
			exp->i += 2;
		else if (var[exp->i] == '$' && ft_is_alpha(var[exp->i + 1])
			&& var[exp->i + 1] != '\"' && var[exp->i + 1] != '\'')
			ft_get_env_value(exp, var);
		else
			exp->new[exp->k++] = var[exp->i++];
	}
	if (var[exp->i] == '\"')
		exp->new[exp->k++] = var[exp->i++];
}

void	ft_unquote(t_expand *exp, char *var)
{
	if (var[exp->i] == '$'
		&& (var[exp->i + 1] == '$' || ft_is_digit(var[exp->i + 1])))
		exp->i += 2;
	else if (var[exp->i] == '$'
		&& var[exp->i + 1] && ft_is_alpha(var[exp->i + 1]))
		ft_get_env_value(exp, var);
	else
		exp->new[exp->k++] = var[exp->i++];
}

char	*ft_replace_it(char *var, t_expand *exp)
{

	exp->new = malloc(ft_count_expand_len(var, exp->env) + 1);
	if (!exp->new)
		return (NULL);
	exp->head = exp->env;
	while (var[exp->i])
	{
		if ((var[exp->i] == '$' && var[exp->i + 1] == '\"')
			|| (var[exp->i] == '$' && var[exp->i + 1] == '\''))
			exp->i++;
		if (var[exp->i] == '\'')
			ft_single_quote(exp, var);
		else if (var[exp->i] == '\"')
			ft_double_quote(exp, var);
		else
			ft_unquote(exp, var);
	}
	return (exp->new[exp->k] = '\0', free(var), exp->new);
}
