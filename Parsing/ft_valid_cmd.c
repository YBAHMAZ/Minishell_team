/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_valid_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 14:39:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/23 10:46:21 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"


int	ft_cmd_len(char *str)
{
	int		i;
	char	quote;
	int		n;

	i = 0;
	n = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
			{
				n++;
				i++;
			}
		}
		else
			n++;
		i++;
	}
	return (n);
}
int	is_contain_quote(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
			return (1);
		i++;
	}
	return (0);
}


char	*ft_update_content(char *str)
{
	int		i;
	char	quote;
	char	*new;
	int		j;

	i = 0;
	j = 0;
	new = malloc(ft_cmd_len(str) + 1);
	if (!new)
		return (NULL);
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
			{
				new[j] = str[i];
				i++;
				j++;
			}
		}
		else
		{
			new[j] = str[i];
			j++;
		}
		i++;
	}
	return (new[j] = '\0', free(str), new);
}


int	ft_valid_cmd(t_command *cmd)
{
	int		i;
	t_redir	*redir;
	
	redir = NULL;
	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (is_contain_quote(cmd->content[i]))
			{
				cmd->content[i] = ft_update_content(cmd->content[i]);
				if (!cmd->content[i])
					return (0);	//!____________LEAKS_____________
			}
			i++;
		}
		redir = cmd->redirs;
		while (redir)
		{
			if (is_contain_quote(redir->file))
			{
				redir->file = ft_update_content(redir->file);
				if (!redir->file)
					return (0);	//!____________LEAKS_____________
			}
			redir = redir->next;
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

// int main()
// {
// 	char *str = "\'\"   ls     \"\'";
// 	printf("len: %d\n", ft_cmd_len(str));
// 	if (is_contain_quote(str))
// 		str = ft_update_content(str);
// 	printf("result: [%s]\n", str);
// 	return 0;
// }
