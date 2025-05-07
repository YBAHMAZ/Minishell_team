/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:01:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/07 11:37:55 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void print_str(*str, t_shell *shell)
{
	int i = 0;

	while (str[i])
	{
		if (str[])
	}
}

int builtin_echo(char **args, t_shell *shell)
{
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
		write(1,"yes\n", 3);
		write(1, args[i], ft_strlen(args[i]));
		printf("%s",args[i]);
		if (args[i + 1])
		write(1, " ", 1);
			// printf(" ");
		i++;
	}
	if (yes)
		write(1, "\n", 1);
		// printf("\n");
	return 0;
}