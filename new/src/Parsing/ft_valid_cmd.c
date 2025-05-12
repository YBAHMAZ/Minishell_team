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

int	ft_cmd_len(char *str)
{
	int		i;
	char	quote;
	int		n;

	i = 0;
	n = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
			{
				n++;
				i++;
			}
		}
		else
			n++;
		i++;
	}
	return (n);
}

int	is_contain_quote(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'' || str[i] == 14 || str[i] == 15)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_update_args(char *str)
{
	int		i;
	char	quote;
	char	*new;
	int		j;

	i = 0;
	j = 0;
	new = malloc(ft_cmd_len(str) + 1);
	if (!new)
		return (free(str), NULL);
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
				new[j++] = str[i++];
		}
		else
		{
			if (str[i] == 14)
				new[j++] = '\"';
			else if (str[i] == 15)
				new[j++] = '\'';
			else
				new[j++] = str[i];
		}
		i++;
	}
	return (new[j] = '\0', free(str), new);
}

int	ft_valid_cmd(t_command *cmd)
{
	int		i;
	t_redir	*redir;

	redir = NULL;
	while (cmd)
	{
		i = 0;
		while (cmd->args[i])
		{
			if (is_contain_quote(cmd->args[i]))
			{
				cmd->args[i] = ft_update_args(cmd->args[i]);
				if (!cmd->args[i])
					return (0);
			}
			i++;
		}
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
