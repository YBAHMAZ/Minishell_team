/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:02:56 by ybahmaz           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/05/21 20:50:42 by hkhairi          ###   ########.fr       */
=======
/*   Updated: 2025/05/22 10:25:27 by ybahmaz          ###   ########.fr       */
>>>>>>> c7d52478c949d6d645e729e18aa3a357aa061c9c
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
			if (!cur->back)
				*env = cur->next;
			else
				cur->back->next = cur->next;
			if (cur->next)
				cur->next->back = cur->back;
			(free(cur->key), free(cur->value), free(cur));
			return ;
		}
		cur = cur->next;
	}
}

<<<<<<< HEAD
int	ft_built_unset(char **args, t_shell *shell , t_expand *exp, t_command *cmds)
=======
int	ft_built_unset(char **args, t_shell *shell, t_expand *exp)
>>>>>>> c7d52478c949d6d645e729e18aa3a357aa061c9c
{
	int		i;

	(void)shell;
	i = 1;
	if (ft_strcmp(args[0], "unset") && args[1])
	{
		while (args[i])
		{
			remove_var_in_env(args[i], &exp->env);
			i++;
		}
	}
	return (1);
}
