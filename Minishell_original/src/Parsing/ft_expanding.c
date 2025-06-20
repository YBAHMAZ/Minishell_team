/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/26 18:21:00 by ybahmaz          ###   ########.fr       */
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

static int	check_space_tabs(t_command *cmd, t_expand *exp, char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != ' ' && str[i] != '\t')
	{
		//if (str[i] == '\'' || str[i] == '\"')
		//	skip_end_of_quote
		i++;
	}
	if (cmd && !exp->is_redir && !is_contain_quote(str)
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

static int	redir_phase(t_command *cmd, t_expand *exp, int n)
{
	t_redir	*redir;

	redir = cmd->redirs;
	if (redir)
		exp->is_redir = 1;
	while (redir)
	{
		if (!ft_check_env_var(cmd, &redir->file, exp, n))
			return (0);
		redir = redir->next;
	}
	return (1);
}

int	ft_expanding(t_command *cmd, t_expand *exp, int n, char	**heredoc)
{
	int		i;

	while (cmd)
	{
		i = 0;
		while (cmd->args[i])
		{
			exp->index = i;
			if (!ft_check_env_var(cmd, &cmd->args[i], exp, n))
				return (0);
			i++;
		}
		if (!redir_phase(cmd, exp, n))
			return (0);
		cmd = cmd->next;
	}
	if (heredoc)
		if (!ft_check_env_var(cmd, heredoc, exp, n))
			return (0);
	return (exp->is_redir = 0, 1);
}
