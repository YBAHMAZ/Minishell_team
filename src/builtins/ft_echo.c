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

void	put_string(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
}

int	check_arg(char *str)
{
	int	i;

	i = 0;
	if (str[i] != '-')
		return (0);
	i++;
	if (str[i] != 'n')
		return (0);
	while (str[i] == 'n')
		i++;
	return (str[i] == '\0');
}

void	ft_my_print(char *str)
{
	if (!str || str[0] == '\0' || str[0] == -1)
		return ;
	put_string(str);
}

int	builtin_echo(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	int	i;
	int	no_newline;

	(void)shell;
	(void)exp;
	(void)cmds;
	i = 1;
	no_newline = 0;
	while (args[i] && check_arg(args[i]))
	{
		no_newline = 1;
		i++;
	}
	while (args[i])
	{
		ft_my_print(args[i]);
		if (args[i + 1])
			put_string(" ");
		i++;
	}
	if (!no_newline)
		put_string("\n");
	return (0);
}
