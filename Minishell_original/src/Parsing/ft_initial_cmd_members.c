/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_initial_cmd_members.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 14:38:45 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/28 17:05:01 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_arr(char **token)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (token[i])
	{
		if (ft_strcmp(token[i], ">") || ft_strcmp(token[i], ">>")
			|| ft_strcmp(token[i], "<") || ft_strcmp(token[i], "<<"))
			i += 2;
		else
		{
			n++;
			i++;
		}
	}
	return (n);
}

int	initialize_cmd_members(t_command **cmd, char **token)
{
	*cmd = malloc(sizeof(t_command));
	if (!*cmd)
		return (0);
	(*cmd)->next = NULL;
	(*cmd)->redirs = NULL;
	(*cmd)->spec = NULL;
	(*cmd)->new_arg = NULL;
	(*cmd)->str_spec = NULL;
	(*cmd)->type_spec = 0;
	(*cmd)->is_exp = 0;
	(*cmd)->fd_in = STDIN_FILENO;
	(*cmd)->fd_out = STDOUT_FILENO;
	(*cmd)->full_path = NULL;
	(*cmd)->args = malloc(sizeof(char *) * (count_arr(token) + 1));
	if (!(*cmd)->args)
		return (0);
	return (1);
}
