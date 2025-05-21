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

int builtin_echo(char **args, t_shell *shell , t_expand *exp)
{
	(void)exp;
	(void)shell;
	int i = 1;
	int yes = 1;

	while (args[i] && strcmp(args[i], "-n") == 0)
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