/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 15:22:38 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/16 16:43:27 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	init_expand(char **env, t_expand *exp)
{
	int	j;

	exp->i = 0;
	exp->k = 0;
	j = 0;
	exp->env = NULL;
	exp->delimiter = NULL;
	while (env[j])
	{
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(env[j])))
			return (ft_lstclear_env(&exp->env), 0);
		j++;
	}
	return (1);
}
