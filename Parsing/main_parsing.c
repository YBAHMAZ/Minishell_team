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

#include "minishell.h"

void	ft_update_values(t_command *cmd)
{
	int			i;

	while (cmd)
	{
		if (cmd->next != NULL)
			cmd->pipe = 1;
		i = 0;
		while (cmd->content[i])
		{
			if (ft_strcmp(cmd->content[i], ">") == 1)
			{
				if (cmd->outfile)
					free(cmd->outfile);
				cmd->append = 1;
				cmd->outfile = ft_strdup(cmd->content[i + 1]);
			}
			else if (ft_strcmp(cmd->content[i], ">>") == 2)
			{
				if (cmd->outfile)
					free(cmd->outfile);
				cmd->append = 2;
				cmd->outfile = ft_strdup(cmd->content[i + 1]);
			}
			else if (ft_strcmp(cmd->content[i], "<") == 1)
			{
				if (cmd->infile)
					free(cmd->infile);
				cmd->infile = ft_strdup(cmd->content[i + 1]);
			}
			else if (ft_strcmp(cmd->content[i], "<<") == 2)
			{
				if (cmd->infile)
					free(cmd->infile);
				cmd->infile = ft_strdup(cmd->content[i + 1]);
			}
			i++;
		}
		cmd = cmd->next;
	}	
}

int ft_main_parsing(char *inp, t_command **command, char **env)
{
	t_command 	*tmp;
	t_command 	*print;
	char		**arr;
	int			i;
	int			j;

	(void)env;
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
		printf("arr[%d] = [%s]\t", i, arr[i]);
		//!			if an error occurs in ft_lstadd_back()
		if (!ft_lstadd_back(command, ft_lstnew(ft_split(arr[i], ' '))))
			return (ft_lstclear(command), ft_free_array(arr), 0);
		i++;
	}
	printf("\n\n\n");
	tmp = *command;
	print = *command;


	//*	ila string ta3 content fih quotes 5asso it7ayed
	if (!ft_valid_cmd(*command))
		return (0);


	//*	Update values
	ft_update_values(tmp);
	


	////?___________________________PRINT____________________________
	j = 1;
	while (print)
	{
		printf("--------------------------NODE %d--------------------------\n", j);
		i = 0;
		while (print->content[i])
		{
			printf("content[%d] = [%s]  ;  ", i, print->content[i]);
			i++;
		}
		printf("\nPIPE = %d\n", print->pipe);
		printf("APPEND = %d\n", print->append);
		printf("OUTFILE = %s\n", print->outfile);
		printf("INFILE = %s\n", print->infile);
		j++;
		print = print->next;
	}
	

	//*	free and clean everything____________________________________
	//ft_lstclear(command);
	//ft_free_array(arr);
	return (1);
}

int main(int ac, char **av, char **env)
{
	t_command	*cmd;

	cmd = NULL;
	(void)ac;
	(void)av;
	//char 		input[] = "ls-l>>file|cat<in.txt";
	//char		str0[] = "ls -la|grep rw-|wc -l>>test.txt";
	//char		str1[] = "ls -la | grep rw- | wc -l";
	//char		str2[] = "ls -la | grep rw- > test.txt";
	//char		str3[] = "ls -la | grep rw- >> test.txt";
	//char		str4[] = "ls -la > test.txt > hello.txt";
	char		str5[] = "\'  ls  \' > \"  test.txt   \"";
	//char		str6[] = "ls < test.txt";
	//char		str7[] = "ls << test.txt << hello.txt";
	// char		str8[] = "\"ls \" \"-la\"";
	if (!ft_main_parsing(str5, &cmd, env))
		return 1;
	return 0;
}
