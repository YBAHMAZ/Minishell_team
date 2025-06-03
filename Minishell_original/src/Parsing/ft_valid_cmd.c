/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_valid_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 14:39:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/26 13:13:21 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	send_string(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i][0] == '\'' && str[i][1] == '\'' && !str[i][2])
		{
			i++;
			continue;
		}
		if (str[i][0] == '\"' && str[i][1] == '\"' && !str[i][2])
		{
			i++;
			continue;
		}
		if (is_contain_quote(str[i]))
		{
			str[i] = ft_update_args(str[i]);
			if (!str[i])
				return (0);
		}
		i++;
	}
	return (1);
}

int	ft_valid_cmd(t_command *cmd)
{
	t_redir	*redir;

	redir = NULL;
	while (cmd)
	{
		if (cmd->str_spec && !send_string(cmd->str_spec))
			return (0);
		if (!send_string(cmd->args))
			return (0);
		redir = cmd->redirs;
		while (redir)
		{
			if (is_contain_quote(redir->file))
			{
				redir->file = ft_update_args(redir->file);
				if (!redir->file)
					return (0);
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
