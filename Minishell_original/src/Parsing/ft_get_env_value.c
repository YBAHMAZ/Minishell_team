/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_env_value.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 11:11:39 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/15 10:46:51 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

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

static int	skip_spaces_tabs(t_env *tmp, int *l, t_expand *exp)
{
	int	n;

	n = 0;
	exp->new[exp->k++] = ' ';
	while (tmp->value[*l] && (tmp->value[*l] == ' ' || tmp->value[*l] == '\t'))
	{
		n = 1;
		(*l)++;
	}
	if (n)
		return (0);
	return (1);
}

static	int	filling_value(t_env *tmp, int *l, t_expand *exp, int n)
{
	if (tmp->value[*l] == '\"')
		exp->new[exp->k++] = 14;
	else if (tmp->value[*l] == '\'')
		exp->new[exp->k++] = 15;
	else
	{
		if ((tmp->value[*l] == ' ' || tmp->value[*l] == '\t')
			&& !n && exp->s)
		{
			if (!skip_spaces_tabs(tmp, l, exp))
				return (0);
		}
		else
			exp->new[exp->k++] = tmp->value[*l];
	}
	return (1);
}

void	ft_search_in_env(t_expand *exp, char *var, int j, int n)
{
	t_env	*tmp;
	int		l;

	tmp = exp->env;
	while (tmp)
	{
		if (ft_strncmp(var + exp->i, tmp->key, j))
		{
			l = 0;
			while (tmp->value && tmp->value[l])
			{
				if (!filling_value(tmp, &l, exp, n))
					continue ;
				l++;
			}
			break ;
		}
		tmp = tmp->next;
	}
}

void	ft_get_env_value(t_expand *exp, char *var, int n)
{
	int		j;
	// int		l;
	// t_env	*tmp;

	exp->i++;
	j = 0;
	while (var[exp->i + j] && (var[exp->i + j] == '_'
			|| ft_is_alpha(var[exp->i + j]) || ft_is_digit(var[exp->i + j])))
		j++;
	ft_search_in_env(exp, var, j, n);
	exp->i += j;
}
