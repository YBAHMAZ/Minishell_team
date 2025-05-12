/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:02:56 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/12 14:59:05 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	remove_var_in_env(char *arg, t_env **env)
{
	t_env	*cur;

	cur = *env;
	while (cur)
	{
		if (ft_strcmp(arg, cur->key))
		{
			//printf("arg = %s\n", arg);
			if (!cur->back) //! First node
			{
				*env = cur->next;
				printf("has entered1\n");
			}
			else
				cur->back->next = cur->next;

			if (cur->next)
			{
				printf("has entered2\n");
				cur->next->back = cur->back;
			}

			//free(cur->key);
			//free(cur->value);
			free(cur);
			return ;
		}
		cur = cur->next;
	}
}

int	ft_built_unset(char **args, t_shell *shell , t_env **env)
{
	int		i;

	(void)shell;
	//printf("arg[0] = %s\n", args[0]);
	//printf("arg[1] = %s\n", args[1]);
	//printf("arg[2] = %s\n", args[2]);
	i = 1;
	if (ft_strcmp(args[0], "unset") && args[1])
	{
		while (args[i])
		{
			remove_var_in_env(args[i], env);
			i++;
		}
		printf("end\n");
	}
	return (1);
}
