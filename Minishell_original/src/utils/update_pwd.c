/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_pwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 10:49:55 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/19 10:50:18 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	update_existing_pwd(t_env *env, char *str)
{
	char	*old_pwd;
	char	*tmp;

	old_pwd = ft_strdup(str);
	if (!old_pwd)
		return (0);
	tmp = env->value;
	env->value = old_pwd;
	free(tmp);
	return (1);
}

static int	add_new_pwd(t_env **env, char *str, int *n)
{
	char	*new;

	new = ft_strjoin("PWD=", str);
	if (!new)
		return (0);
	if (!ft_lstadd_back_env(env, ft_lstnew_env(new)))
	{
		free(new);
		ft_lstclear_env(env);
		return (0);
	}
	free(new);
	*n = 1;
	return (1);
}

int	check_pwd(t_env *env, char *str)
{
	static int	n = 0;
	t_env		*tmp_env;

	while (env)
	{
		if (ft_strcmp(env->key, "PWD") && n == 1)
			return (update_existing_pwd(env, str));
		else if (n != 1)
			return (add_new_pwd(&env, str, &n));
		env = env->next;
	}
	tmp_env = env;
	while (tmp_env)
	{
		if (ft_strcmp(tmp_env->key, "PWD"))
		{
			n = 1;
			break ;
		}
		tmp_env = tmp_env->next;
	}
	return (1);
}
