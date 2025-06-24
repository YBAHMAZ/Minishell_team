/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_value_len.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 13:20:21 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/19 10:12:22 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	skip_end_of_quote(char *var, int *i, int *len, char c)
{
	if (var[*i] == c)
	{
		(*i)++;
		(*len)++;
	}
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
	while (var[(*i) + j] && (var[(*i) + j] == '_'
			|| ft_is_alpha(var[(*i) + j]) || ft_is_digit(var[(*i) + j])))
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

int	ft_exit_status_len(t_expand *exp)
{
	char	*str;
	int		len;
	int		i;

	len = 0;
	str = ft_itoa(exp->shell->exit_status);
	if (!str)
		return (exp->fail = 1, -1);
	i = -1;
	while (str[++i])
		len++;
	return (free(str), len);
}

int	count_double_quote(char *var, int *i, int *len, t_expand *exp)
{
	if (var[*i] == '$' && (var[(*i) + 1] == '$'
			|| ft_is_digit(var[(*i) + 1])))
		(*i) += 2;
	else if (var[*i] == '$'
		&& (var[(*i) + 1] == '_' || ft_is_alpha(var[(*i) + 1])))
		*len += get_env_value_len(var, i, exp->env);
	else if (var[*i] == '$' && var[(*i) + 1] == '?')
	{
		(*i) += 2;
		*len += ft_exit_status_len(exp);
		if (exp->fail == 1)
			return (-1);
	}
	else
	{
		(*len)++;
		(*i)++;
	}
	return (1);
}
