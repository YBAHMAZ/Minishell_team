/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_count_expand_len.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 08:31:24 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/07 10:08:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	single_quote_len(char *var, int *i)
{
	int	len;

	len = 1;
	(*i)++;
	while (var[*i] && var[*i] != '\'')
	{
		(*i)++;
		len++;
	}
	if (var[*i] == '\'')
	{
		(*i)++;
		len++;
	}
	return (len);
}

int	get_env_value_len(char *var, int *i, t_env *env)
{
	int		j;
	t_env	*head;
	int		len;

	j = 0;
	len = 0;
	head = env;
	(*i)++;
	while (var[(*i) + j] && var[(*i) + j] != '$' && var[(*i) + j] != ' '
		&& var[(*i) + j] != '\"' && var[(*i) + j] != '\'')
		j++;
	while (env)
	{
		if (ft_strncmp(var + *i, env->key, j))
		{
			len = ft_strlen(env->value);
			env = head;
			break ;
		}
		env = env->next;
	}
	(*i) += j;
	return (len);
}

int	double_quote_len(char *var, int *i, t_env *env)
{
	int	len;

	len = 1;
	(*i)++;
	while (var[*i] && var[*i] != '\"')
	{
		if (var[*i] == '$' && var[(*i) + 1] == '$')
			(*i) += 2;
		else if (var[*i] == '$'
			&& var[(*i) + 1] != '\"' && var[(*i) + 1] != '\'')
			len += get_env_value_len(var, i, env);
		else
		{
			len++;
			(*i)++;
		}
	}
	if (var[*i] == '\"')
	{
		(*i)++;
		len++;
	}
	return (len);
}

int	unquote_len(char *var, int *i, t_env *env)
{
	int	len;

	len = 0;
	if (var[*i] == '$' && var[(*i) + 1] == '$')
		(*i) += 2;
	else if (var[(*i)] == '$' && var[(*i) + 1])
		len += get_env_value_len(var, i, env);
	else
	{
		len++;
		(*i)++;
	}
	return (len);
}

int	ft_count_expand_len(char *var, t_env *env)
{
	int	len;
	int	i;

	i = 0;
	len = 0;
	while (var[i])
	{
		if ((var[i] == '$'
				&& var[i + 1] == '\'') || (var[i] == '$' && var[i + 1] == '\"'))
			i++;
		if (var[i] == '\'')
			len += single_quote_len(var, &i);
		else if (var[i] == '\"')
			len += double_quote_len(var, &i, env);
		else
			len += unquote_len(var, &i, env);
	}
	return (len);
}
