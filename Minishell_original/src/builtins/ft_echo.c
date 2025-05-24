/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:01:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 18:39:34 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int check_arg(char *str)
{
	int i = 0;

	if (str[i] == '-')
		i++;
	while (str[i] == 'n' && str[0] == '-')
		i++;
	if (str[i] == '\0')
		return 1;
	return 0;
}

int builtin_echo(char **args, t_shell *shell , t_expand *exp, t_command *cmds)
{
	(void)exp;
	(void)shell;
	int i = 1;
	int yes = 1;

	while (args[i] && (strcmp(args[i], "-n") == 0 || check_arg(args[i])))
	{
		yes = 0;
		i++;
	}
	while (args[i])
	{
		printf("%s", args[i]);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (yes)
		printf("\n");
	return 0;
}
