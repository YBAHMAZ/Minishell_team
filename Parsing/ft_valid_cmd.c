/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_valid_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 14:39:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/22 16:08:07 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"


//int	ft_cmd_len(char *str, int *start, int *end)
//{
//	int	i;
//	int	n;

//	i = 0;
//	n = 0;
//	while (str[i])
//	{
//		if(str[i] == '\"')
//			n++;
//		i++;
//	}
//	return (n);
//}

int	is_contain_quote(char *str)
{
	int		i;
	char	quote;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			if (str[i] == quote)
			{
				
			}
		}
		i++;
	}
	return (0)
}


int	ft_valid_cmd(t_command *cmd)
{
	int	i;
	
	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (is_contain_quote(cmd->content[i]))
			{
				//*	apply function
			}
			i++;
		}
		
		cmd = cmd->next;
	}
	
	return (1);
}

//?	Original____________________________________________
//int	ft_valid_cmd(t_command *command)
//{
//	int		i;
//	t_redir	*redir;

//	redir = NULL;
//	while (command)
//	{
//		i = 0;
//		while (command->content[i])
//		{
//			if (command->content[i][0] == '\"' || command->content[i][0] == '\'')
//			{
//				command->content[i] = ft_strndup(command->content[i] + 1, ft_strlen(command->content[i]) - 2);
//				if (!command->content[i])
//					return (0);
//			}
//			i++;
//		}
//		redir = command->redirs;
//		while (redir)
//		{
//			if (redir->file[0] == '\"' || redir->file[0] == '\'')
//			{
//				redir->file = ft_strndup(redir->file + 1, ft_strlen(redir->file) - 2);
//				if (!redir->file)
//					return (0);
//			}
//			redir = redir->next;
//		}
		
//		command = command->next;
//	}
//	return (1);
//}

//int main()
//{
//	char str[] = "\"'ls'\"";
	//printf("%d\n", ft_cmd_len(str));
//	return 0;
//}
