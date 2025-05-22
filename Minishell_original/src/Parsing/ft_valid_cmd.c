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

void	filling_inside_quote(char *str, char *new, int *i, int *j)
{
	char	quote;

	quote = str[*i];
	(*i)++;
	while (str[*i] && str[*i] != quote)
	{
		new[*j] = str[*i];
		(*j)++;
		(*i)++;
	}
}

char	*ft_update_args(char *str)
{
	char	*new;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new = malloc(ft_cmd_len(str) + 1);
	if (!new)
		return (free(str), NULL);
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
			filling_inside_quote(str, new, &i, &j);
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

int	send_string(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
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
