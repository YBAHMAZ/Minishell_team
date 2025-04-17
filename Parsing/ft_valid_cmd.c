/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_valid_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 14:39:27 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/17 17:05:44 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


int	ft_valid_cmd(t_command *command)
{
	int	i;
	printf("hiii\n");
	while (command)
	{
		i = 0;
		while (command->content[i])
		{
			if (command->content[i][0] == '\"' || command->content[i][0] == '\'')
			{
				command->content[i] = ft_strndup(command->content[i] + 1, ft_strlen(command->content[i]) - 2);
				if (!command->content[i])
					return (0);
			}
			i++;
		}
		command = command->next;
	}
	return (1);
}
//? "ls
