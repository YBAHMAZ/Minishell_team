/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 15:22:38 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/14 10:59:12 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	init_expand(char **env, t_expand *exp)
{
	int		j;
	char	*str;
	char	*str2;
	
	exp->i = 0;
	exp->index = -1;
	exp->s = 0;
	exp->k = 0;
	j = 0;
	str = NULL;
	exp->env = NULL;
	exp->new = NULL;
	//exp->new_spec = malloc(sizeof(t_new));
	//if (!exp->new_spec)
	//	return (0);
	exp->delimiter = NULL;
	if (!env[0])
	{
		
		str = getcwd(NULL, 0);
		str2 = ft_strjoin("PWD=", str);
		free(str);
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env("PATH=/usr/local/bin:/usr/local/sbin:/usr/bin:/usr/sbin:/bin:/sbin:.")))
			return (ft_lstclear_env(&exp->env), 0);
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(str2)))
			return (ft_lstclear_env(&exp->env), 0);
		free(str2);
	}
	else
	{
		while (env[j])
		{
			if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(env[j])))
				return (ft_lstclear_env(&exp->env), 0);
			j++;
		}
	}
	exp->shell = malloc(sizeof(t_shell));
	if (!exp->shell)
		return (ft_lstclear_env(&exp->env), 0);
	return (1);
}
