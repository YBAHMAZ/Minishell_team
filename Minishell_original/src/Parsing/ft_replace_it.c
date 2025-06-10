/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_replace_it.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 10:55:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/10 15:18:31 by ybahmaz          ###   ########.fr       */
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

int	ft_double_quote(t_expand *exp, char *var, t_shell *shell, int n)
{
	exp->new[exp->k++] = var[exp->i++];
	while (var[exp->i] && var[exp->i] != '\"')
	{
		if (var[exp->i] == '$'
			&& (var[exp->i + 1] == '$' || ft_is_digit(var[exp->i + 1])))
			exp->i += 2;
		else if (var[exp->i] == '$' && var[exp->i + 1] == '?')
		{
			if (!ft_exit_status(exp, shell))
				return (0);
			exp->i += 2;
		}
		else if (var[exp->i] == '$'
			&& (var[exp->i + 1] == '_' || ft_is_alpha(var[exp->i + 1])))
		{
			exp->s = 0;
			ft_get_env_value(exp, var, n);
		}
		else
			exp->new[exp->k++] = var[exp->i++];
	}
	if (var[exp->i] == '\"')
		exp->new[exp->k++] = var[exp->i++];
	return (1);
}

int	ft_unquote(t_expand *exp, char *var, t_shell *shell, int n)
{
	if (var[exp->i] == '$'
		&& (var[exp->i + 1] == '$' || ft_is_digit(var[exp->i + 1])))
		exp->i += 2;
	else if (var[exp->i] == '$' && var[exp->i + 1] == '?')
	{
		if (!ft_exit_status(exp, shell))
			return (0);
		exp->i += 2;
	}
	else if (var[exp->i] == '$' && var[exp->i + 1]
		&& (var[exp->i + 1] == '_' || ft_is_alpha(var[exp->i + 1])))
	{
		exp->s = 1;
		ft_get_env_value(exp, var, n);
	}
	else
		exp->new[exp->k++] = var[exp->i++];
	return (1);
}

static void	handle_special_cases(int n, char *var, t_expand *exp)
{
	if (n && ((var[exp->i] == '$' && var[exp->i + 1] == '\"')
			|| (var[exp->i] == '$' && var[exp->i + 1] == '\'')))
		exp->new[exp->k++] = var[exp->i++];
	else if (!n && ((var[exp->i] == '$' && var[exp->i + 1] == '\"')
			|| (var[exp->i] == '$' && var[exp->i + 1] == '\'')))
		exp->i++;
}

char	*ft_replace_it(char *var, t_expand *exp, int n)
{
	int	len;

	len = ft_count_expand_len(var, exp, n);
	exp->new = malloc(len + 1);
	if (len < 0 || !exp->new)
		return (NULL);
	while (var[exp->i])
	{
		handle_special_cases(n, var, exp);
		if (var[exp->i] == '\'' && !n)
			ft_single_quote(exp, var);
		else if (var[exp->i] == '\"')
		{
			if (!ft_double_quote(exp, var, exp->shell, n))
				return (NULL);
		}
		else
		{
			if (!ft_unquote(exp, var, exp->shell, n))
				return (NULL);
		}
	}
	return (exp->new[exp->k] = '\0', exp->i = 0,
		exp->k = 0, exp->s = 0, free(var), exp->new);
}
