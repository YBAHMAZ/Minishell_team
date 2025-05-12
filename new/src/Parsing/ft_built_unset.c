/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:02:56 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/10 16:34:07 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	remove_var_in_env(t_env **env)
{
	if (!(*env)->back)
	{
		(*env)->next->back = (*env)->back;
		free((*env));
	}
}

int	ft_built_unset(char **args, t_shell *shell , t_env *env)
{
	int		i;
	t_env	*head;

	head = env;
	i = 1;
	if (ft_strcmp(args[0], "unset") && args[1])
	{
		while (args[i])
		{
			while (head)
			{
				if (ft_strcmp(args[i], head->key))
				{
					remove_var_in_env(&head);
					//if (!head->back)
					
					//head->next->back = head->back;
					//head->back->next = head->next;
					//free(head);
				}	
				head = head->next;
			}
			head = env;
			i++;
		}
	}
	return (1);
}
