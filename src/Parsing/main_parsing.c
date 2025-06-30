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
	if (!ft_lstadd_back_redir(redir, ft_lstnew_redir(token[*i], type, 0)))
		return (0);
	return (1);
}

static int	filling_args_and_redir(int *j, char **token, t_command *cmd, int *k)
{
	if (ft_strcmp(token[*j], ">") || ft_strcmp(token[*j], ">>")
		|| ft_strcmp(token[*j], "<") || ft_strcmp(token[*j], "<<"))
	{
		if (!parse_redirections(&cmd->redirs, token, j))
			return (0);
	}
	else
	{
		cmd->args[*k] = ft_strdup(token[*j]);
		if (!cmd->args[*k])
			return (0);
		(*k)++;
	}
	return (1);
}

int	filling_phase(char **token, t_command *cmd, t_command **cmd_lst, int n)
{
	int	j;
	int	k;

	j = -1;
	k = 0;
	while (token[++j])
	{
		if (!filling_args_and_redir(&j, token, cmd, &k))
			return (0);
	}
	cmd->args[k] = NULL;
	cmd->node = n;
	if (!ft_lstadd_back_command(cmd_lst, cmd))
		return (0);
	return (ft_free_array(token), 1);
}

static int	next_phase(t_command *cmd_lst, t_expand *exp)
{
	t_command	*tmp;

	tmp = cmd_lst;
	exp->new_spec = NULL;
	if (!ft_expanding(cmd_lst, exp, 0, NULL))
		return (0);
	tmp = cmd_lst;
	if (exp->new_spec && exp->new_spec->str_spec)
	{
		if (!ft_realloc_args(tmp, exp))
			return (0);
	}
	tmp = cmd_lst;
	if (!ft_valid_cmd(tmp))
		return (0);
	//?___________________________PRINT____________________________
	// int i = 1;
    // while (tmp)
    // {
    //    printf("\n\033[1;37m|______________________NODE %d_________________________|\n\n", i);
	// 	int j = 0;
    //    while (tmp->args[j])
    //    {
    //        printf("\033[1;32margs[%d]: \033[1;33m[%s]    ", j, tmp->args[j]);
    //        j++;
    //    }
	// 	printf("\n");
    //    t_redir *r = tmp->redirs;
    //    while (r)
    //    {
    //        printf("\033[1;36mredir: type = %d, file = [%s]\n", r->type, r->file);
    //        r = r->next;
    //    }
    //    tmp = tmp->next;
	// 	i++;
    // }

	//*	free and clean everything____________________________________
	return (1);
}

int	ft_main_parsing(char *inp, t_command **cmd_lst, t_expand *exp)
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
			return (ft_free_array(arr), free_command_list(cmd_lst, exp), 0);
		if (!initialize_cmd_members(&cmd, token))
			return (ft_free_array(arr), ft_free_array(token),
				free_command_list(cmd_lst, exp), 0);
		if (!filling_phase(token, cmd, cmd_lst, i))
			return (ft_free_array(token), ft_free_array(arr),
				free_command_list(cmd_lst, exp), 0);
	}
	if (!next_phase(*cmd_lst, exp))
		return (ft_free_array(arr), free_command_list(cmd_lst, exp), 0);
	return (ft_free_array(arr), 1);
}
