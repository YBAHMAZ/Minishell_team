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

static int	redir_phase(t_command *cmd, t_expand *exp, int n)
{
	t_redir	*redir;

	redir = cmd->redirs;
	if (redir)
		exp->is_redir = 1;
	while (redir)
	{
		exp->type = redir->type;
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
		exp->is_redir = 0;
		cmd = cmd->next;
	}
	if (heredoc)
		if (!ft_check_env_var(cmd, heredoc, exp, n))
			return (0);
	return (exp->is_redir = 0, exp->type = -1, 1);
}
