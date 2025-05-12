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

int	ft_is_env_var(char *var)
{
	int	i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

int	ft_check_env_var(t_command *cmd, char **str, t_expand *exp)
{
	int	i;

	if (ft_is_env_var(*str))
	{
		printf("before = %s\n", *str);
		*str = ft_replace_it(*str, exp);
		printf("after = %s\n", *str);
		if (!*str)
			return (0);
		i = 0;
		while ((*str)[i] && (*str)[i] != ' ')
			i++;
		if ((*str)[i] == ' ')
		{
			cmd->type_spec = 1;
			cmd->str_spec = ft_split(*str, ' ');
			if (!cmd->str_spec)
				return (0);	//!_______________LEAKS______________
		}
	}
	return (1);
}

int	ft_expanding(t_command *cmd, t_expand *exp)
{
	int		i;
	t_redir	*redir;

	redir = NULL;
	while (cmd)
	{
		i = 0;
		while (cmd->args[i])
		{
			if (!ft_check_env_var(cmd, &cmd->args[i], exp))
				return (0);
			i++;
		}
		redir = cmd->redirs;
		while (redir)
		{
			if (!ft_check_env_var(cmd, &redir->file, exp))
				return (0);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
