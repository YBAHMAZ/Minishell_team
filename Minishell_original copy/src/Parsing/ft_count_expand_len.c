/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_count_expand_len.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 08:31:24 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/06 11:57:19 by ybahmaz          ###   ########.fr       */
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
	return (skip_end_of_quote(var, i, &len, '\''), len);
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

int	ft_exit_status_len(t_shell *shell)
{
	char	*str;
	int		len;
	int		i;

	len = 0;
	str = ft_itoa(shell->exit_status);
	if (!str)
		return (-1);
	i = -1;
	while (str[++i])
		len++;
	return (free(str), len);
}

int	double_quote_len(char *var, int *i, t_env *env, t_shell *shell)
{
	int	len;

	len = 1;
	(*i)++;
	while (var[*i] && var[*i] != '\"')
	{
		if (var[*i] == '$' && (var[(*i) + 1] == '$'
				|| ft_is_digit(var[(*i) + 1])))
			(*i) += 2;
		else if (var[*i] == '$'
			&& (var[(*i) + 1] == '_' || ft_is_alpha(var[(*i) + 1])))
			len += get_env_value_len(var, i, env);
		else if (var[*i] == '$' && var[(*i) + 1] == '?')
		{
			(*i) += 2;
			len += ft_exit_status_len(shell);
			if (len == -1)
				return (-1);
		}
		else
		{
			len++;
			(*i)++;
		}
	}
	return (skip_end_of_quote(var, i, &len, '\"'), len);
}

int	unquote_len(char *var, int *i, t_env *env, t_shell *shell)
{
	int	len;

	len = 0;
	if (var[*i] == '$' && (var[(*i) + 1] == '$' || ft_is_digit(var[(*i) + 1])))
		(*i) += 2;
	else if (var[(*i)] == '$' && var[(*i) + 1]
		&& (var[(*i) + 1] == '_' || ft_is_alpha(var[(*i) + 1])))
		len += get_env_value_len(var, i, env);
	else if (var[*i] == '$' && var[(*i) + 1] == '?')
	{
		(*i) += 2;
		len += ft_exit_status_len(shell);
		if (len == -1)
			return (-1);
	}
	else
	{
		len++;
		(*i)++;
	}
	return (len);
}

int	handle_special_cases(int n, int *i, int *len, char *var)
{
	if (n && ((var[(*i)] == '$' && var[(*i) + 1] == '\'')
			|| (var[(*i)] == '$' && var[(*i) + 1] == '\"')))
	{
		len++;
		(*i)++;
		return (1);
	}
	else if (!n && ((var[(*i)] == '$' && var[(*i) + 1] == '\'')
			|| (var[(*i)] == '$' && var[(*i) + 1] == '\"')))
	{
		(*i)++;
		return (1);
	}
	return (0);
}

int	ft_count_expand_len(char *var, t_expand *exp, int n)
{
	int	len;
	int	i;

	i = 0;
	len = 0;
	while (var[i])
	{
		if (len < 0)
			return (-1);
		if (handle_special_cases(n, &i, &len, var))
			continue ;
		if (var[i] == '\'' && !n)
			len += single_quote_len(var, &i);
		else if (var[i] == '\"')
			len += double_quote_len(var, &i, exp->env, exp->shell);
		else
			len += unquote_len(var, &i, exp->env, exp->shell);
	}
	return (len);
}
