/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:09:45 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/09 11:17:05 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	ft_print_error(char c)
{
	if (c == 's')
		write(2, "Syntax Error\n", 13);
	else if (c == 'v')
		write(2, "export: not a valid identifier\n", 31);
	else if (c == 'h')
		write(2, "bash: maximum here-document count exceeded\n", 43);
}

char	*ft_check_error_execve(char *str)
{
	if (ft_strchr(str, '/'))
		return ("No such file or directory");
	else
		return ("command not found");
}

void	ft_print_error_command(char c, char *str, char *str2)
{
	if (c == 'r')
		write(2, "bash: $cmd: ambiguous redirect\n", 31);
	if (c == 'c')
	{
		write(2, "minishell: ", ft_strlen("minishell: "));
		if ((str[0] == '\'' || str[0] == '"') && str[2] == '\0')
			write(2, '\0', 1);
		else
			write(2, str, ft_strlen(str));
		write(2, ": ", 2);
		write(2, str2, ft_strlen(str2));
		write(2, "\n", 2);
	}
	if (c == 'b')
	{
		write(2, str, ft_strlen(str));
		write(2, ": ", 2);
		write(2, str, ft_strlen(str2));
		write(2, "\n", 1);
	}
	if (c == 'k')
		write(2, str, ft_strlen(str));
}
