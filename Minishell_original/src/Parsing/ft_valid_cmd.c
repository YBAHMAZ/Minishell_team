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
		//printf("str = %s\n", str[i]);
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

static int 	is_ambiguous(char *file)
{
	int	i;

	i = 0;
	while (file[i] && (file[i] == ' ' || file[i] == '\t'))
		i++;
	if (!file[i])
		return (1); //*  aimbeguous
	while (file[i] && file[i] != ' ' && file[i] != '\t')
		i++;
	if (!file[i])
		return (0); //! no aimbeguous
	while (file[i] && (file[i] == ' ' || file[i] == '\t'))
		i++;
	if (!file[i])
		return (0); //! no aimbeguous
	else
		return (1); //*	aimbeguous
}

static	char	*skip_space_redir(char	*file)
{
	int		i;
	int		j;
	char	*new;

	i = 0;
	while (file[i] && (file[i] == ' ' || file[i] == '\t'))
		i++;
	j = 0;
	while (file[j + i] && file[j + i] != ' ' && file[i] != '\t')
		j++;
	new = malloc(j + 1);
	if (!new)
		return (NULL);
	j = 0;
	while (file[i] && file[i] != ' ' && file[i] != '\t')
	{
		new[j] = file[i];
		j++;
		i++;
	}
	new[j] = '\0';
	free(file);
	return (new);
}

int	ft_valid_cmd(t_command *cmd)
{
	t_redir	*redir;
	int		n;

	redir = NULL;
	while (cmd)
	{
		//if (cmd->str_spec && !send_string(cmd->str_spec))
		//	return (0);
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
			else
			{
				n = is_ambiguous(redir->file);
				if (!n)
				{
					redir->is_aimbeg = 0;
					redir->file = skip_space_redir(redir->file);
					if (!redir->file)
					return (0);
				}
				else
					redir->is_aimbeg = 1;
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
