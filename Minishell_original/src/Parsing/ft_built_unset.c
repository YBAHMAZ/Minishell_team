/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:02:56 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/03 17:44:36 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	remove_var_in_env(char *arg, t_env **env)
{
	t_env	*cur;

	if (arg[0] == '_')
	{
		printf("is\n");	//@______Must_remove_it_____
		return ;
	}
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

int	ft_built_unset(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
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
