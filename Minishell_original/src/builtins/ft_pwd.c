/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:01:41 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:42:33 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"



int builtin_pwd(char **args, t_shell *shell , t_expand *exp)
{
	(void)args;
	(void)shell;
	(void)exp;
	char *str;
	str = getcwd(0, 0);
	if (str)
		printf("%s\n", str);
	else
	{
		perror("pwd");
		return (127);
	}
	free(str);
	return 0;
}

