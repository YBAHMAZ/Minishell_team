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
	int i = 0;

	if (!str || str[0] == '\0')
		return 0;

	if (str[0] == '+' || str[0] == '-')
		i++;

	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return 0;
		i++;
	}
	return 1;
}

int	ft_strtoll(const char *str, long long *out)
{
	int			sign = 1;
	long long	result = 0;
	int			i = 0;

	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!ft_isdigit(str[i]))
		return 1;
	while (ft_isdigit(str[i]))
	{
		int digit = str[i] - '0';

		if (sign == 1 && (result > (LLONG_MAX - digit) / 10))
			return 1;
		if (sign == -1 && (result > (-(LLONG_MIN + digit)) / 10))
			return 1;

		result = result * 10 + digit;
		i++;
	}
	if (str[i] != '\0')
		return 1;
	*out = result * sign;
	return 0;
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
			printf("minishell: exit: %s: numeric argument required\n", args[1]);
			return (write(1, "exit\n", 5), exit(2), 0);
		}
		else if (args[2])
		{
			dprintf(2, "minishell: exit: too many arguments\n");
			return (1);
		}
		else
			return (write(1, "exit\n", 5), exit((unsigned char)status), 0);
	}
	return (write(1, "exit\n", 5), exit(0), 0);
}
