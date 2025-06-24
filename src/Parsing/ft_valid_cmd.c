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

static int	is_ambiguous(char *file)
{
	if (!file || !file[0] || file[0] == -1)
		return (1);
	if (count_w(file, " \t") != 1)
		return (1);
	return (0);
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
	while (file[j + i] && file[j + i] != ' ' && file[j + i] != '\t')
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

static int	check_file_redir(t_redir *redir)
{
	int	n;

	n = is_ambiguous(redir->file);
	if (n == 1)
		redir->is_aimbeg = 1;
	else
	{
		if (is_contain_quote(redir->file))
		{
			redir->file = ft_update_args(redir->file);
			if (!redir->file)
				return (0);
		}
		else if (!n)
		{
			redir->is_aimbeg = 0;
			redir->file = skip_space_redir(redir->file);
			if (!redir->file)
				return (0);
		}
	}
	return (1);
}

int	ft_valid_cmd(t_command *cmd)
{
	t_redir	*redir;

	redir = NULL;
	while (cmd)
	{
		if (!send_string(cmd->args))
			return (0);
		redir = cmd->redirs;
		while (redir)
		{
			if (!check_file_redir(redir))
				return (0);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
