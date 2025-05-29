/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 18:24:53 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:42:48 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char *ft_strdup_cd_2(char *str, char *str2)
{
	if (!str || !str2)
		return NULL;
	int lent1 = ft_strlen(str);
	int lent2 = ft_strlen(str2);
	int i = 0;
	int j = 0;
	char *new = (char *)malloc(sizeof(char) * (lent1 + lent2 + 1));
	while (str[i])
	{
		new[i] = str[i];
		i++;
	}
	while (str2[j])
	{
		new[i] = str2[j];
		i++;
		j++;
	}
	new[i] = '\0';
	return (new);
}

char *ft_strdup_cd_(char *str)
{
	if (!str)
		return NULL;
	int lent1 = ft_strlen(str);
	int i = 0;
	char *new = (char *)malloc(sizeof(char) * (lent1 + 1));
	while (str[i])
	{
		new[i] = str[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

int check_if(char *str)
{
	
	if (str[0] == '~')
		return 1;
	return 0;
}

int ft_count_arg(char **arg)
{
	int i;

	i = 0;
	while (arg[i])
		i++;
	if (i > 2)
	{
		ft_print_error_command('k', "Minishell : cd: too many arguments\n", NULL);
		return 0;
	}
	return 1;
}
// if we do unset HOME
// char *str_cheak(char *str, t_env *env)
// {
// 	char *tmp = ft_getenv(env, "USER");
// 	char *tmp_2 = ft_strjoin("/home/",tmp);
// 	free(tmp);
// 	if (str == NULL)
// 		return  tmp_2;
// 	return str;
// }

int builtin_cd(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
    char *path;
    (void)exp;
	char *str;

	if (!ft_count_arg(args))
	{
		return 1;
	}
    else if (args[1] == NULL)
	{
		// str = str_cheak(ft_getenv(exp->env, "HOME"), exp->env);
        path = ft_strdup_cd_(ft_getenv(exp->env, "HOME"));
	}
    else if (check_if(args[1]))
	{
		// str = str_cheak(ft_getenv(exp->env, "HOME"), exp->env);
        path = ft_strdup_cd_2(ft_getenv(exp->env, "HOME"), args[1] + 1);
	}
    else
        path = ft_strdup_cd_(args[1]);
    if (!path)
    {
        write(2, "cd: HOME not set\n", 17);
        return (1);
    }
    if (chdir(path) != 0)
    {
        perror("cd");
        free(path);
        return (1);
    }
    free(path);
    update_cwd(shell);
    return (0);
}





// int	builtin_cd(char **args, t_shell *shell , t_expand *exp)
// {
// 	char *path;
// 	char *cwd;
// 	(void)exp;
// 	(void)shell;
// 	char *old;
// 	//! if i enter just cd

// 	if (args[1] == NULL)
// 		path = ft_strdup_cd_(getenv("HOME"));
// 	else if (args[1] && check_if(args[1]))
// 		path = ft_strdup_cd_2(getenv("HOME"), args[1] + 1);
// 	else
// 		path = ft_strdup_cd_(args[1]);
// 	if (!path)
// 	{
// 		write(2, "cd: HOME not set\n", 17);
// 		old = shell->cwd;
// 		shell->cwd = ft_strjoin(old, "..");
// 		free(old);
// 		return (127);
// 	}
// 	if (chdir(path) != 0)
// 	{
// 		perror("cd");
// 		return (127);
// 	}
// 	free(path);
// 	return (0);
// }

