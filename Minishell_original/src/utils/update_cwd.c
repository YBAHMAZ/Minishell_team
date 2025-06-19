/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_cwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 11:29:50 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/19 10:56:18 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	update_existing_oldpwd(t_env *env, char *str)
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

static int	add_new_oldpwd(t_env **env, char *str, int *n)
{
	char	*new;

	new = ft_strjoin("OLDPWD=", str);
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

int	check_old_pwd(t_env *env, char *str)
{
	static int	n = 0;
	t_env		*tmp_env;

	while (env)
	{
		if (ft_strcmp(env->key, "OLDPWD") && n == 1)
			return (update_existing_oldpwd(env, str));
		else if (n != 1)
			return (add_new_oldpwd(&env, str, &n));
		env = env->next;
	}
	tmp_env = env;
	while (tmp_env)
	{
		if (ft_strcmp(tmp_env->key, "OLDPWD"))
		{
			n = 1;
			break ;
		}
		tmp_env = tmp_env->next;
	}
	return (1);
}


void	update_cwd(t_shell *shell, t_env *env)
{
	char	*cwd;
	char	*old;

	cwd = getcwd(NULL, 0);
	old = shell->cwd;
	if (cwd)
	{
		if (shell->cwd)
			check_old_pwd(env, shell->cwd);
		shell->cwd = cwd;
	}
	else if (old)
	{
		ft_print_error_command('k', "cd: error retrieving current directory"
			": getcwd: cannot access parent directories", NULL);
		shell->cwd = ft_strjoin(old, "/..");
	}
	else
	{
		ft_print_error_command('k', "getcwd: cannot access parent directories:"
			" No such file or directory\n", NULL);
		shell->cwd = NULL;
	}
	if (!check_pwd(env, shell->cwd))
				ft_print_error_command('k', "Error : failed pwd !\n"
					, NULL);
	if (old)
		free(old);
}
