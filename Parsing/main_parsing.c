/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:10:17 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/10 11:32:48 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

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

int	ft_main_parsing(char *inp, t_command **command_list, char **env)
{
	t_command 	*tmp;
	t_command 	*cmd;
	char		**arr;
	char		**token;
	int			i;
	int			j;
	int			k;

	*command_list = NULL;
	//*	check all errors________________________________
	if (!ft_check_error(inp))
		return (0);
	//*	if inp is not separated_________________________
	if (!ft_is_separated(inp))
	{
		inp = ft_update_input(inp);
		if (!inp)
			return (free(inp), 0);
		printf("After separated : %s\n\n", inp);
	}
	i = 0;
	arr = ft_split(inp, '|');
	if (!arr)
		return (0);
	//*	filling_______________________________________
	while (arr[i])
	{
		token = ft_split(arr[i], ' ');
		if (!token || !ft_is_token_valid(token))
			return (0);	//!	__________LEAKS____________
		cmd = malloc(sizeof(t_command));
		if (!cmd)
			return (ft_free_array(arr), 0);
		cmd->next = NULL;
		cmd->redirs = NULL;
		cmd->content = malloc(sizeof(char *) * (count_arr(token) + 1));
		if (!cmd->content)
			return (0);	//!	__________LEAKS____________
		j = 0;
		k = 0;
		while (token[j])
		{
			if (ft_strcmp(token[j], ">") || ft_strcmp(token[j], ">>")
				|| ft_strcmp(token[j], "<") || ft_strcmp(token[j], "<<"))
			{
				if (!parse_redirections(&cmd->redirs, token, &j))
					return (0);
			}
			else
				cmd->content[k++] = ft_strdup(token[j]);
			j++;
		}
		cmd->content[k] = NULL;
		if (!ft_lstadd_back_command(command_list, cmd))
			return (0);	//!______________LEAKS______________
		i++;
	}
	tmp = *command_list;

	//*	Expending Part______________________________
	if (!ft_expanding(*command_list, env))
		return (0);



	//*	if found quotes in content should skip it_________________________________
	if (!ft_valid_cmd(tmp))
	 	return (0);	//!______________LEAKS________________
	











	////?___________________________PRINT____________________________
	i = 1;
    while (tmp)
    {
        printf("______________________NODE %d_________________________\n\n", i);
		j = 0;
        while (tmp->content[j])
        {
            printf(" content[%d]: [%s]    ", j, tmp->content[j]);
            j++;
        }
		printf("\n");
        t_redir *r = tmp->redirs;
        while (r)
        {
            printf("  redir: type = %d, file = [%s]\n", r->type, r->file);
            r = r->next;
        }
        tmp = tmp->next;
		i++;
    }

	//*	free and clean everything____________________________________
	//ft_lstclear(command);
	//ft_free_array(arr);
	return (1);
}

int main(int ac, char **av, char **env)
{
	t_command	*cmd;
	char		*string;

	(void)ac;
	(void)av;
	cmd = NULL;
	while (1)
	{
		string = readline("\001\033[0;32m\002[FREE@PALESTINE] \001\033[0;31m\002✗\001\033[0m\002  ");
		if (!string)
			return (0);
		add_history(string);
		if (!ft_main_parsing(string, &cmd, env))
			continue;
	}
	return 0;
}
