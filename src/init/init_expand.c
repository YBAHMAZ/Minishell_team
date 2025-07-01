/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 15:22:38 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/07/01 13:17:35 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	init_env_if_empty(t_expand *exp)
{
	char	*str;
	char	*str2;

	str = getcwd(NULL, 0);
	str2 = ft_strjoin("PWD=", str);
	free(str);
	if (!str2)
		return (0);
	if (!ft_lstadd_back_env(&exp->env,
			ft_lstnew_env(
				"PATH=/usr/local/bin:/usr/local/sbin:"
				"/usr/bin:/usr/sbin:/bin:/sbin:.", 0)))
		return (free(str2), ft_lstclear_env(&exp->env), 0);
	if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(str2, 1)))
		return (free(str2), ft_lstclear_env(&exp->env), 0);
	(free(str2), str2 = ft_strdup("OLDPWD"));
	if (!str2)
		return (0);
	if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(str2, 1)))
		return (free(str2), ft_lstclear_env(&exp->env), 0);
	return (free(str2), 1);
}

int	copy_env_to_list(char **env, t_expand *exp)
{
	int	j;

	j = 0;
	while (env[j])
	{
		if (!ft_lstadd_back_env(&exp->env, ft_lstnew_env(env[j], 1)))
			return (ft_lstclear_env(&exp->env), 0);
		j++;
	}
	return (1);
}

int	init_expand(char **env, t_expand *exp)
{
	exp->i = 0;
	exp->index = -1;
	exp->is_redir = 0;
	exp->s = 0;
	exp->k = 0;
	exp->fail = 0;
	exp->env = NULL;
	exp->new = NULL;
	exp->delimiter = NULL;
	exp->filename = NULL;
	exp->heredoc_path = NULL;
	if (!env[0])
	{
		if (!init_env_if_empty(exp))
			return (0);
	}
	else
	{
		if (!copy_env_to_list(env, exp))
			return (0);
	}
	exp->shell = malloc(sizeof(t_shell));
	if (!exp->shell)
		return (ft_lstclear_env(&exp->env), 0);
	return (exp->type = -1, exp->builtins = NULL, 1);
}
