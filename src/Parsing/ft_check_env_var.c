/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_env_var.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 16:46:14 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 19:41:52 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_is_env_var(char *var, t_command *cmd, int n, t_expand *exp)
{
	int	i;

	i = 0;
	if (!n && cmd->redirs && cmd->redirs->type == REDIR_HEREDOC)
	{
		(free(exp->delimiter), exp->delimiter = NULL);
		if (check_after_dollar(cmd->redirs->file))
			cmd->redirs->file = edit_redir_file(cmd->redirs->file);
		exp->delimiter = ft_strdup(cmd->redirs->file);
		if (!exp->delimiter)
			return (-1);
		return (0);
	}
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

static int	check_space_tabs(t_command *cmd, t_expand *exp, char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != ' ' && str[i] != '\t')
		i++;
	if (cmd && !exp->is_redir && (str[i] == ' ' || str[i] == '\t'))
	{
		if (!ft_lstadd_back_spec(&exp->new_spec,
				ft_lstnew_spec(ft_strdup(str), exp->index, cmd->node)))
			return (0);
	}
	return (1);
}

int	ft_check_env_var(t_command *cmd, char **str, t_expand *exp, int n)
{
	int	r;

	r = ft_is_env_var(*str, cmd, n, exp);
	if (r == 1)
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
	else if (r == 0)
		exp->index = -1;
	else
		return (0);
	return (1);
}
