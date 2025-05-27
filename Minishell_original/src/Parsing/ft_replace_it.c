/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_replace_it.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 10:55:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/27 10:40:58 by hkhairi          ###   ########.fr       */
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

void	ft_search_in_env(t_expand *exp, char *var, int j)
{
	t_env	*tmp;
	int		l;

	tmp = exp->env;
	while (tmp)
	{
		if (ft_strncmp(var + exp->i, tmp->key, j))
		{
			l = 0;
			while (tmp->value[l])
			{
				if (tmp->value[l] == '\"')
					exp->new[exp->k++] = 14;
				else if (tmp->value[l] == '\'')
					exp->new[exp->k++] = 15;
				else
					exp->new[exp->k++] = tmp->value[l];
				l++;
			}
			break ;
		}
		tmp = tmp->next;
	}
}

void	ft_get_env_value(t_expand *exp, char *var)
{
	int		j;
	int		l;
	t_env	*tmp;

	exp->i++;
	j = 0;
	while (var[exp->i + j]
		&& (var[exp->i + j] == '_'
			|| ft_is_alpha(var[exp->i + j]) || ft_is_digit(var[exp->i + j])))
		j++;
	ft_search_in_env(exp, var, j);
	exp->i += j;
}

int	ft_exit_status(t_expand *exp, t_shell *shell)
{
	char	*str;
	int		i;

	str = ft_itoa(shell->exit_status);
	if (!str)
		return (0);
	i = -1;
	while (str[++i])
		exp->new[exp->k++] = str[i];
	return (free(str), 1);
}

int	ft_double_quote(t_expand *exp, char *var, t_shell *shell)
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
			ft_get_env_value(exp, var);
		else
			exp->new[exp->k++] = var[exp->i++];
	}
	if (var[exp->i] == '\"')
		exp->new[exp->k++] = var[exp->i++];
	return (1);
}

int	ft_unquote(t_expand *exp, char *var, t_shell *shell)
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
		ft_get_env_value(exp, var);
	else
		exp->new[exp->k++] = var[exp->i++];
	return (1);
}

char	*ft_replace_it(char *var, t_expand *exp)
{
	int	len;

	// len = ft_count_expand_len(var, exp->env, exp->shell);
	len = ft_count_expand_len(var, exp);
	exp->new = malloc(len + 1);
	if (len < 0 || !exp->new)
		return (NULL);
	while (var[exp->i])
	{
		if ((var[exp->i] == '$' && var[exp->i + 1] == '\"')
			|| (var[exp->i] == '$' && var[exp->i + 1] == '\''))
			exp->i++;
		if (var[exp->i] == '\'')
			ft_single_quote(exp, var);
		else if (var[exp->i] == '\"')
		{
			if (!ft_double_quote(exp, var, exp->shell))
				return (NULL);
		}
		else
		{
			if (!ft_unquote(exp, var, exp->shell))
				return (NULL);
		}
	}
	return (exp->new[exp->k] = '\0', free(var), exp->new);
}
