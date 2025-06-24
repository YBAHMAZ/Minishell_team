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

char	*ft_strdup_cd_(char *str)
{
	int		lent1;
	int		i;
	char	*new;

	lent1 = ft_strlen(str);
	i = 0;
	new = (char *)malloc(sizeof(char) * (lent1 + 1));
	if (!str)
		return (NULL);
	while (str[i])
	{
		new[i] = str[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

int	check_if(char *str)
{
	if (str[0] == '~')
		return (1);
	return (0);
}

int	ft_count_arg(char **arg)
{
	int	i;

	i = 0;
	while (arg[i])
		i++;
	if (i > 2)
	{
		ft_print_error_command('k', "Minishell : cd: too many arguments\n",
			NULL);
		return (0);
	}
	return (1);
}

int	builtin_cd(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	char	*path;

	(void)exp;
	(void)cmds;
	if (!ft_count_arg(args))
		return (1);
	else if (args[1] == NULL)
		path = ft_strdup_cd_(ft_getenv(exp->env, "HOME"));
	else if (args[1][0] == '\0')
		return (0);
	else if (check_if(args[1]))
		path = ft_strjoin(ft_getenv(exp->env, "HOME"), args[1] + 1);
	else
		path = ft_strdup_cd_(args[1]);
	if (!path)
		return (write(2, "cd: HOME not set\n", 17), 1);
	if (chdir(path) != 0)
	{
		perror("cd");
		free(path);
		return (1);
	}
	free(path);
	update_cwd(shell, exp->env);
	return (0);
}
