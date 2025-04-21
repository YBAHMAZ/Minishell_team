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

int ft_main_parsing(char *inp, t_command **command_list)
{
	t_command 	*tmp;
	t_command 	*cmd;
	t_command 	*print;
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
		inp = ft_update_inp(inp);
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
		if (!token)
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
			return (0);
		i++;
	}
	printf("\n\n");
	tmp = *command_list;

	//*	if found quotes in content should skip it
	// if (!ft_valid_cmd(*command_list)) 
	// 	return (0);

	////?___________________________PRINT____________________________
	i = 0;
    while (tmp)
    {
        printf("______________________NODE %d_________________________\n\n", i);
		j = 0;
        while (tmp->content[j])
        {
            printf(" content[%d]: %s    ", j, tmp->content[j]);
            j++;
        }
		printf("\n");
        t_redir *r = tmp->redirs;
        while (r)
        {
            printf("  redir: type = %d, file = %s\n", r->type, r->file);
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

int main()
{
	t_command *cmd;

	cmd = NULL;
	//char 		input[] = "ls-l>>file|cat<in.txt";
	char		str0[] = "\'ls\'<<wc -l << hello";
	// char		str1[] = "ls -la | grep rw- | wc -l";
	//char		str2[] = "ls -la | grep rw- > test.txt";
	//char		str3[] = "ls -la | grep rw- >> test.txt";
	// char		str4[] = "\"ls -la\" \"> test.txt > hello.txt\"";
	// char		str5[] = "\"wc -l\">test.txt >> hello.txt | grep -rw < ybahmaz";
	// char		str6[] = "ls -la > \"   test.txt\" > \"  hello  \"";
	//char		str7[] = "ls << test.txt << hello.txt";
	// char		str8[] = "ls > >";

	printf("----------------> %s <----------------\n\n", str0);
	if (!ft_main_parsing(str0, &cmd))
		return 1;
	return 0;
}
