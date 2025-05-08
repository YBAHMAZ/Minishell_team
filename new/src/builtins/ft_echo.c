/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:01:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:44:02 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


// int ft_is_builtins_echo(t_command *cmd, t_init_builtins *builtins)
// {
//     if (!cmd->args || !cmd->args[0])
//         return 0;
// 	t_init_builtins *cur = builtins;
//     char *cmd_name = cmd->args[0];
// 	while (cur)
// 	{
// 		if (strcmp(cmd_name, cur->name) == 0)
// 		{
// 			return 1; 
// 		}
// 		cur = cur->next;
// 	}
// 	return 0;
// }

int builtin_echo(char **args, t_shell *shell , t_env *env)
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
		// if (ft_is_builtins())
		write(1, args[i], ft_strlen(args[i]));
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