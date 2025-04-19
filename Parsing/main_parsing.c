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

//void	ft_update_values(t_command *cmd)
//{
//	int			i;

//	while (cmd)
//	{
//		i = 0;
//		while (cmd->content[i])
//		{
//			if (ft_strcmp(cmd->content[i], ">") == 1)
//			{
//				if (cmd->outfile)
//					free(cmd->outfile);
//				cmd->append = 1;
//				cmd->outfile = ft_strdup(cmd->content[i + 1]);
//			}
//			else if (ft_strcmp(cmd->content[i], ">>") == 2)
//			{
//				if (cmd->outfile)
//					free(cmd->outfile);
//				cmd->append = 2;
//				cmd->outfile = ft_strdup(cmd->content[i + 1]);
//			}
//			else if (ft_strcmp(cmd->content[i], "<") == 1)
//			{
//				if (cmd->infile)
//					free(cmd->infile);
//				cmd->infile = ft_strdup(cmd->content[i + 1]);
//			}
//			else if (ft_strcmp(cmd->content[i], "<<") == 2)
//			{
//				if (cmd->infile)
//					free(cmd->infile);
//				cmd->infile = ft_strdup(cmd->content[i + 1]);
//			}
//			i++;
//		}
//		cmd = cmd->next;
//	}	
//}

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
	else
		return (0); // just in case it’s not a redirection
	(*i)++;
	if (!token[*i])
		return (0);
	if (!ft_lstadd_back_redir(redir, ft_lstnew_redir(token[*i], type)))
		return (0);

	return (1);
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

	*command_list = NULL;
	printf("----------------> %s <----------------\n\n", inp);
	if (!ft_check_error(inp))
		return (0);
	if (!ft_is_separated(inp))
	{
		inp = ft_update_inp(inp);
		if (!inp)
			return (free(inp), 0);
	}
	i = 0;
	//*	check all errors_________________________________
	arr = ft_split(inp, '|');
	if (!arr)
		return (0);
	//*	Fill linked list__________________________________
	while (arr[i])
	{
		token = ft_split(arr[i], ' ');
		if (!token)
			return (0);
		cmd = ft_lstnew_command(token);
		if (!cmd)
			return (ft_free_array(arr), 0);
		j = 0;
		int k = 0;
		while (token[j])
		{
			if (ft_strcmp(token[j], ">") || ft_strcmp(token[j], ">>")
				|| ft_strcmp(token[j], "<") || ft_strcmp(token[j], "<<"))
			{
				if (!parse_redirections(&cmd->redirs, token, &j))
					return (0);
				//j++;
			}
			else
			{
				cmd->content[k++] = ft_strdup(token[j]);
				
				j++;
			}
			j++;
		}
		if (!ft_lstadd_back_command(command_list, cmd))
			return (0);
		i++;
	}
	printf("\n\n");
	tmp = *command_list;

	//i = 0;
	//while (tmp)
	//{
	//	j = 0;
	//	while (tmp->content[j])
	//	{
	//		j++;
	//	}
		
	//	tmp = tmp->next;
	//}
	

	//*	if found quotes in content should skip it
	if (!ft_valid_cmd(*command_list))
		return (0);

	////?___________________________PRINT____________________________
	i = 0;
    while (cmd)
    {
        printf("__________________________________NODE %d__________________________________\n\n", i);
		j = 0;
        while (cmd->content[j])
        {
            printf(" content[%d]: %s\t", j, cmd->content[j]);
            j++;
        }
		printf("\n");
        t_redir *r = cmd->redirs;
        while (r)
        {
            printf("  redir: type=%d, file=%s\n", r->type, r->file);
            r = r->next;
        }
        cmd = cmd->next;
        i = 0;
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
	//char		str0[] = "ls -la|grep rw-|wc -l>>test.txt";
	//char		str1[] = "ls -la | grep rw- | wc -l";
	//char		str2[] = "ls -la | grep rw- > test.txt";
	//char		str3[] = "ls -la | grep rw- >> test.txt";
	//char		str4[] = "ls -la > test.txt > hello.txt";
	//char		str5[] = "\'  ls  \' > \"  test.txt   \"";
	char		str6[] = "ls -la > test.txt > hello";
	//char		str7[] = "ls << test.txt << hello.txt";
	// char		str8[] = "ls > >";
	if (!ft_main_parsing(str6, &cmd))
		return 1;
	return 0;
}
