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

int ft_main_parsing(char *inp, t_command **command)
{
	char		**arr;
	int			i;
	int			j;

	i = 0;
	//*	check all errors
	if (!ft_check_error(inp))
		return (0);
	//*	Fill linked list
	while (inp[i])
	{
		if (inp[i] == '|' || inp[i] == '>' || inp[i] == '<')	//* check tokens
		{
			arr = ft_split_inp(inp);	//*	split input
			if (!arr)
				return (0);	//! leaks!!
			j = 0;
			while (arr[j])
			{
				//*	ila tra error f lstadd_back
				if (!ft_lstadd_back(command, ft_lstnew(ft_split(arr[j]), 0)))
					return (0);	//!leaks!!
				j++;
			}
			break;	//*	break when 'content' is full
		}
		i++;
	}

	t_command *tmp = *command;
	//*	Update command->type
	i = 0;
	while (arr[i] && *command)
	{
		if (ft_strcmp(arr[i], "|"))
			(*command)->type = 1;
		else if (ft_strcmp(arr[i], ">") == 1)
			(*command)->type = 2;
		else if (ft_strcmp(arr[i], "<") == 1)
			(*command)->type = 3;
		else if (ft_strcmp(arr[i], ">>") == 2)
			(*command)->type = 4;
		else if (ft_strcmp(arr[i], "<<") == 2)
			(*command)->type = 5;
		(*command) = (*command)->next;
		i++;
	}

	//?--------------------------Print---------------------------
	printf("Bash: %s\n\n", inp);
	i = 0;
	while (arr[i])
	{
		printf("arr[%d] = \"%s\"\t", i, arr[i]);
		i++;
	}
	printf("\n\n");
	while (tmp)
	{
		i = 0;
		while ((tmp)->content[i])
		{
			printf("cmd[%d] = \"%s\"\t", i+1, (tmp)->content[i]);
			i++;
		}
		printf("TYPE = %d\n", tmp->type);
		(tmp) = (tmp)->next;
	}
	//*	free and clean everything
	ft_lstclear(&tmp);
	return (1);
}

int main()
{
	t_command	*cmd;

	cmd = NULL;
	char		str[] = "\'ls\' -la| wc -l> test.txt";
	if (!ft_main_parsing(str, &cmd))
		return 1;
	//!		Check "ls" -la | wc -la > test.txt
	//!		Check 'ls' -la | wc -la > test.txt
	//!		Check ls '|' wc -la
	return 0;
}
