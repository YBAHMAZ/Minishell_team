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

int	check_args_err(char *av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (av[i] == ' ')
			return (0);
		i++;
	}
	return (1);
}

//*	Check tokens--------------------------
//int	ft_check_tokens(char ch)
//{
//	if (ch == '|')
//		return (1);
//	if (ch == '>')
//		return (2);
//	if (ch == '<')
//		return (3);
//	if (ch == '>>')
//		cmd->type = 4;
//	if (ch == '<<')
//		cmd->type = 5;
//	return (0);
//}
//*	-----------------------------------------

int ft_main_parsing(char *inp, t_command *command)
{
	int			i;
	int			j;
	char		**part;
	int			n;

	n = 0;
	i = 0;

	//*	declare function for check all errors

	while (inp[i])
	{
		if (inp[i] == 34 || inp[i] == 39)
		{
			if (!check_args_err(inp + i))
				return (ft_print_error(inp, 'c'), ft_lstclear(&command), 0);
			i++;
		}
		if ((inp[i] == '|' || inp[i] == '>' || inp[i] == '<') && !n) //* adds more tokens
		{
			part = ft_split_inp(inp);
			if (!part)
				return (0);	//* leaks!!
			j = 0;
			while (part[j])
			{
				//*	ila tra error f lstadd_back
				if (ft_lstadd_back(&command, ft_lstnew(ft_split(part[j], ' '), 0)))
					return (0);	//*leaks!!
				j++;
			}
			n = 1;
		}
		i++;
	}

	//*	Update content------------------------
	while (command)
	{
		i = 0;
		while (command->content[i + 1])
			i++;
		if (ft_strcmp(command->content[i], "|"))
			(command->type = 1, free(command->content[i]), command->content[i] = NULL);
		else if (ft_strcmp(command->content[i], ">"))
			(command->type = 2, free(command->content[i]), command->content[i] = NULL);
		else if (ft_strcmp(command->content[i], "<"))
			(command->type = 3, free(command->content[i]), command->content[i] = NULL);
		else if (ft_strcmp(command->content[i], ">>"))
			(command->type = 4, free(command->content[i]), command->content[i] = NULL);
		else if (ft_strcmp(command->content[i], "<<"))
			(command->type = 5, free(command->content[i]), command->content[i] = NULL);
		command = command->next;
	}
	ft_lstclear(&command);
	return (1);
}

