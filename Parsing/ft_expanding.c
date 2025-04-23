/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/22 06:24:49 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_is_exp_var(char *var)
{
	int i;

	i = 0;
	while (var[i])
	{
		if ()
		i++;
	}
	
}

int	ft_expanding(t_command *cmd, char **env)
{
	t_expand	*exp_var;
	int			i;
	int			j;

	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (ft_is_exp_var(cmd->content[i]))
			i++;
		}
		
		cmd = cmd->next;
	}
	
	return (1);
}