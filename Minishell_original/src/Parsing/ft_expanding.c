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

int	initial_str_spec(t_command *cmd, char *str, t_expand *exp)
{
	char	**tmp;

	cmd->type_spec = 1;
	if (!ft_lstadd_back_spec(&exp->spec,
			ft_lstnew_spec(ft_split(str, " \t"))))
		return (0);
	if (cmd->str_spec)
		ft_free_array(cmd->str_spec);
	tmp = ft_split(str, " \t");
	if (!tmp)
		return (0);
	cmd->str_spec = tmp;
	return (1);
}

int	ft_check_env_var(t_command *cmd, char **str, t_expand *exp, int n)
{
	int		i;

	if (ft_is_env_var(*str, cmd, n, exp))
	{
		*str = ft_replace_it(*str, exp, n);
		if (!**str)
		{
			//@(free(*str), *str = malloc(3);
			//@if (!*str)
			//@	return (0);
			//@return (str[0][0] = '\'', str[0][1] = '\'', 1);
			return (1);
		}
		if (!*str)
			return (0);
		i = 0;
		while ((*str)[i] && (*str)[i] != ' ' && (*str)[i] != '\t')
			i++;
		if (cmd && !is_contain_quote(*str) && ((*str)[i] == ' ' || (*str)[i] == '\t'))
		{
			if (!initial_str_spec(cmd, *str, exp))
				return (0);
			exp->spec->index = exp->index;
		}
	}
	else
		exp->index = -1;
	return (1);
}

int	ft_expanding(t_command *cmd, t_expand *exp, int n, char	**heredoc)
{
	int		i;
	t_redir	*redir;

	redir = NULL;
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
		redir = cmd->redirs;
		while (redir)
		{
			if (!ft_check_env_var(cmd, &redir->file, exp, n))
				return (0);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	if (heredoc)
		if (!ft_check_env_var(cmd, heredoc, exp, n))
			return (0);
	return (1);
}
