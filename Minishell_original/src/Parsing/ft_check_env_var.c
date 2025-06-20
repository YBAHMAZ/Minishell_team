/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_env_var.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 16:46:14 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/20 18:04:51 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_is_env_var(char *var, t_command *cmd, int n, t_expand *exp)
{
	int	i;

	i = 0;
	if (!n && cmd->redirs && cmd->redirs->type == REDIR_HEREDOC)
		return (free(exp->delimiter), exp->delimiter = NULL,
			exp->delimiter = ft_strdup(cmd->redirs->file), 0);
	while (var && var[i])
	{
		if (var[i] == '$')
		{
			if (!n && !is_contain_quote(var))
				cmd->is_exp = 1;
			return (1);
		}
		i++;
	}
	return (0);
}

static int	first_check(char *str, int *p, int *j)
{
	while (str[*j])
	{
		if (str[*j] == '\'' || str[*j] == '\"')
		{
			ft_skip_inside_quote(j, str);
			if (str[*j] == '\0')
				return (1);
			*p = *j;
		}
		else
			(*j)++;
	}
	return (0);
}

static int	check_space_tabs(t_command *cmd, t_expand *exp, char *str)
{
	int	i;
	int	j;
	int	p;

	j = 0;
	p = 0;
	if (first_check(str, &p, &j))
		return (1);
	i = 0;
	while (str[i] && str[i] != ' ' && str[i] != '\t')
		i++;
	if (cmd && !exp->is_redir && !is_contain_quote(str + p)
		&& (str[i] == ' ' || str[i] == '\t'))
	{
		if (!ft_lstadd_back_spec(&exp->new_spec,
				ft_lstnew_spec(ft_strdup(str), exp->index, cmd->node)))
			return (0);
	}
	return (1);
}

int	ft_check_env_var(t_command *cmd, char **str, t_expand *exp, int n)
{
	if (ft_is_env_var(*str, cmd, n, exp))
	{
		*str = ft_replace_it(*str, exp, n);
		if (!n && !str[0][0])
		{
			(free(*str), *str = malloc(2));
			if (!*str)
				return (0);
			(*str)[0] = -1;
			(*str)[1] = '\0';
			return (1);
		}
		if (!*str)
			return (0);
		if (!check_space_tabs(cmd, exp, *str))
			return (0);
	}
	else
		exp->index = -1;
	return (1);
}
