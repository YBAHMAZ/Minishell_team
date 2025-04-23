/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/23 18:16:16 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_is_exp_var(char *var)
{
	int i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

char	*ft_extarct_env_var(char *var, char **env)
{
	int	i;

	i = 0;
}

int	ft_expanding(t_command *cmd, char **env)
{
	t_expand	*expand;
	int			i;
	char		*value;

	expand = NULL;
	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (ft_is_exp_var(cmd->content[i]))
			{
				if (!ft_lstadd_back_expand(&expand, ft_lstnew_expand(cmd->content[i] + 1, NULL)))
					return (0);
				
			}
			i++;
		}
		cmd = cmd->next;
	}
	
	return (1);
}
