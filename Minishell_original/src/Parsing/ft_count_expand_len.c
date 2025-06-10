/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_count_expand_len.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 08:31:24 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/09 13:21:55 by ybahmaz          ###   ########.fr       */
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
	return (skip_end_of_quote(var, i, &len, '\''), len);
}

int	double_quote_len(char *var, int *i, t_expand *exp)
{
	int	len;

	len = 1;
	(*i)++;
	while (var[*i] && var[*i] != '\"')
	{
		if (count_double_quote(var, i, &len, exp) == -1)
			return (-1);
	}
	return (skip_end_of_quote(var, i, &len, '\"'), len);
}

int	unquote_len(char *var, int *i, t_expand *exp)
{
	int	len;

	len = 0;
	if (var[*i] == '$' && (var[(*i) + 1] == '$' || ft_is_digit(var[(*i) + 1])))
		(*i) += 2;
	else if (var[(*i)] == '$' && var[(*i) + 1]
		&& (var[(*i) + 1] == '_' || ft_is_alpha(var[(*i) + 1])))
		len += get_env_value_len(var, i, exp->env);
	else if (var[*i] == '$' && var[(*i) + 1] == '?')
	{
		(*i) += 2;
		len += ft_exit_status_len(exp->shell);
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

static void	handle_special_cases(int n, char *var, int *len, int *i)
{
	if (n && ((var[*i] == '$' && var[(*i) + 1] == '\'')
			|| (var[*i] == '$' && var[(*i) + 1] == '\"')))
	{
		(*len)++;
		(*i)++;
	}
	else if (!n && ((var[*i] == '$' && var[(*i) + 1] == '\'')
			|| (var[*i] == '$' && var[(*i) + 1] == '\"')))
		(*i)++;
}

//@	add variable n_check for check if ft_itoa failed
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
		handle_special_cases(n, var, &len, &i);
		if (var[i] == '\'' && !n)
			len += single_quote_len(var, &i);
		else if (var[i] == '\"')
			len += double_quote_len(var, &i, exp);
		else
			len += unquote_len(var, &i, exp);
	}
	return (len);
}
