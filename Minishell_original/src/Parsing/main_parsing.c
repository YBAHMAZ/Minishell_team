/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 10:02:30 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/21 22:47:18 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	parse_redirections(t_redir **redir, char **token, int *i)
{
	t_redir_type	type;

	if (ft_strcmp(token[*i], ">"))
		type = REDIR_OUT;
	else if (ft_strcmp(token[*i], "<"))
		type = REDIR_IN;
	else if (ft_strcmp(token[*i], ">>"))
		type = REDIR_APPEND;
	else if (ft_strcmp(token[*i], "<<"))
		type = REDIR_HEREDOC;
	(*i)++;
	if (!token[*i])
		return (0);
	if (!ft_lstadd_back_redir(redir, ft_lstnew_redir(token[*i], type)))
		return (0);
	return (1);
}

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

int	filling_phase(char **token, t_command *cmd, t_command **cmd_lst)
{
	int	j;
	int	k;

	j = -1;
	k = 0;
	while (token[++j])
	{
		if (ft_strcmp(token[j], ">") || ft_strcmp(token[j], ">>")
			|| ft_strcmp(token[j], "<") || ft_strcmp(token[j], "<<"))
		{
			if (!parse_redirections(&cmd->redirs, token, &j))
				return (0);
		}
		else
		{
			cmd->args[k] = ft_strdup(token[j]);
			if (!cmd->args[k])
				return (0);
			k++;
		}
	}
	cmd->args[k] = NULL;
	if (!ft_lstadd_back_command(cmd_lst, cmd))
		return (0);
	return (ft_free_array(token), 1);
}

int	initialize_cmd_members(t_command **cmd, char **token)
{
	*cmd = malloc(sizeof(t_command));
	if (!*cmd)
		return (0);
	(*cmd)->next = NULL;
	(*cmd)->redirs = NULL;
	(*cmd)->new_arg = NULL;
	(*cmd)->str_spec = NULL;
	(*cmd)->type_spec = 0;
	(*cmd)->fd_in = STDIN_FILENO;
	(*cmd)->fd_out = STDOUT_FILENO;
	(*cmd)->args = malloc(sizeof(char *) * (count_arr(token) + 1));
	if (!(*cmd)->args)
		return (0);
	return (1);
}

int	next_phase(t_command *cmd_lst, t_expand *exp, t_shell *shell)
{
	t_command	*tmp;

	tmp = cmd_lst;
	if (!ft_expanding(cmd_lst, exp, 0, NULL, shell))
		return (0);
	if (!ft_valid_cmd(tmp))
		return (0);
	// hhhhhh ana li badalet hena 
	return 1;
}

int	ft_main_parsing(char *inp, t_command **cmd_lst, t_expand *exp,
	t_shell *shell)
{
	t_command	*cmd;
	char		**arr;
	char		**token;
	int			i;

	*cmd_lst = NULL;
	i = -1;
	arr = ft_split(inp, "|");
	if (!arr)
		return (0);
	while (arr[++i])
	{
		token = ft_split(arr[i], " \t");
		if (!token)
			return (ft_free_array(arr), ft_lstclear_cmd(cmd_lst), 0);
		if (!initialize_cmd_members(&cmd, token))
			return (ft_free_array(arr), ft_free_array(token),
				ft_lstclear_cmd(cmd_lst), 0);
		if (!filling_phase(token, cmd, cmd_lst))
			return (ft_free_array(token), ft_free_array(arr),
				ft_lstclear_cmd(cmd_lst), 0);
	}
	if (!next_phase(*cmd_lst, exp, shell))
		return (ft_free_array(arr), ft_lstclear_cmd(cmd_lst), 0);
	return (ft_free_array(arr), 1);
}
