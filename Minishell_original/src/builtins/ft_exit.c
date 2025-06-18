/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:02:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/11 20:15:52 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int	is_number(const char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[0] == '+' || str[0] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	builtin_exit(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	long long	status;

	(void)shell;
	(void)exp;
	(void)cmds;
	if (args[1])
	{
		if (!is_number(args[1]) || ft_strtoll(args[1], &status))
		{
			write(2, " numeric argument required\n", 27);
			return (write(1, "exit\n", 5), exit(2), 0);
		}
		else if (args[2])
		{
			write(2, " too many arguments\n", 20);
			return (1);
		}
		else
			return (write(1, "exit\n", 5), exit((unsigned char)status), 0);
	}
	close(exp->shell->saved_stdin);
	close(exp->shell->saved_stdout);
	return (write(1, "exit\n", 5), exit(0), 0);
}
