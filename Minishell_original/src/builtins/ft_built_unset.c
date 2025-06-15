/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_built_unset.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:02:56 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/15 13:32:38 by hkhairi          ###   ########.fr       */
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

int	ft_built_unset(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	int		i;
	//t_spec	*tmp;

	(void)shell;
	(void)cmds;
	//tmp = exp->spec;
	if (ft_strcmp(args[0], "unset") && args[1])
	{
		//while (tmp)
		//{
		//	i = -1;
		//	while (tmp->str_spec[++i])
		//		remove_var_in_env(tmp->str_spec[i], &exp->env);
		//	tmp = tmp->next;
		//}
		i = 1;
		while (args[i])
		{
			remove_var_in_env(args[i], &exp->env);
			i++;
		}
	}
	return (0);
}
