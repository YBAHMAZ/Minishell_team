/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:02:15 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/20 17:03:58 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_path(char *str)
{
	int	lent;

	lent = ft_strlen(str);
	if (str[lent - 1] == '.')
		return (0);
	return (1);
}

int	builtin_env(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	t_env	*tmp;

	(void)args;
	(void)shell;
	(void)cmds;
	if (!exp->env)
		return (127);
	tmp = exp->env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "PATH"))
		{
			if (tmp->value && check_path(tmp->value))
				printf("%s=%s\n", tmp->key, tmp->value);
		}
		else
		{
			if (tmp->value)
				printf("%s=%s\n", tmp->key, tmp->value);
		}
		tmp = tmp->next;
	}
	return (0);
}
