/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 15:22:38 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/12 18:10:23 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	init_expand(char **env, t_expand *exp)
{
	int	j;

	exp->i = 0;
	exp->k = 0;
	exp->head = NULL;
	j = 0;
	while (env[j])
	{
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(env[j])))
			return (ft_lstclear_env(&exp->env), 0);
		j++;
	}
	return (1);
}
