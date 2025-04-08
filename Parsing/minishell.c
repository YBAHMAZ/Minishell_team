/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:10:17 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/08 17:57:16 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_check_err(char *str)
{
	int i;
	int	j;
	
	i = 0;
	while (str[i])
	{
		if (str[i] == '<')
		{
			j = i;
			while (str[j] && str[i] == ' ')
				i++;
		}
		i++;
		arr[0] == 
	}
}

int main(int argc, char *argv[])
{
	t_command	command;

	
	if (!ft_check_err(argv[1]))
		reurn (1);
	return 0;
}
 