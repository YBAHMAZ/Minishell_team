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

void handel_dollar(char *str, t_shell *shell)
{
	int i = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] == '?')
		{
			printf("%d", shell->exit_status);
			i += 2;
		}
		else
			printf("%c", str[i]);	
		i++;
	}
}

int builtin_echo(char **args, t_shell *shell , t_expand *exp)
{
	(void)exp;
	int i = 1;
	int yes = 1;

	while (args[i] && strcmp(args[i], "-n") == 0)
	{
		yes = 0;
		i++;
	}
	while (args[i])
	{
		if (strcmp(args[i], "$?") == 0)
			printf("%d", shell->exit_status);
		else
			handel_dollar(args[i], shell);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (yes)
		printf("\n");
	return 0;
}