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

#include "parsing.h"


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
		if (str[i] == '\"' || str[i] == '\'')
			return (1);
		i++;
	}
	return (0);
}


char	*ft_update_content(char *str, int *n)
{
	int		i;
	char	quote;
	char	*new;
	int		j;

	i = 0;
	j = 0;
	new = malloc(ft_cmd_len(str) + 1);
	if (!new)
		return (NULL);
	while (str[i])
	{
		if ((str[i] == '$' && str[i + 1] == '\"') || (str[i] == '$' && str[i + 1] == '\''))
			i++;
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
			{
				if ((quote == '\'' && str[i] == '$') || (str[i] == '$' && str[i + 1] == '\"') || (str[i] == '$' && str[i + 1] == '\''))
					*n = 1;	//*	if n is equal 0 must expand, if doesn't mustn't expand
				new[j] = str[i];
				i++;
				j++;
			}
		}
		else
		{
			new[j] = str[i];
			j++;
		}
		i++;
	}
	return (new[j] = '\0', free(str), new);
}


int	ft_valid_cmd(t_command *cmd, int *n)
{
	int		i;
	t_redir	*redir;
	
	redir = NULL;
	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (is_contain_quote(cmd->content[i]))
			{
				cmd->content[i] = ft_update_content(cmd->content[i], n);
				if (!cmd->content[i])
					return (0);	//!____________LEAKS_____________
			}
			i++;
		}
		redir = cmd->redirs;
		while (redir)
		{
			if (is_contain_quote(redir->file))
			{
				redir->file = ft_update_content(redir->file, n);
				if (!redir->file)
					return (0);	//!____________LEAKS_____________
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
