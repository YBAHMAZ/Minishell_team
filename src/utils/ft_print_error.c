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

char	*ft_strjoin3(char *s1, char *s2, char *s3)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(s1, s2);
	res = ft_strjoin(tmp, s3);
	free(tmp);
	return (res);
}

char	*ft_strjoin4(char *s1, char *s2, char *s3, char *s4)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin3(s1, s2, s3);
	res = ft_strjoin(tmp, s4);
	free(tmp);
	return (res);
}

void	ft_print_error(char c)
{
	if (c == 's')
		write(2, "Syntax Error\n", 13);
	else if (c == 'v')
		write(2, "export: not a valid identifier\n", 31);
	else if (c == 'h')
		write(2, "bash: maximum here-document count exceeded\n", 43);
	else if (c == 'p')
		write(2, "pwd: error retrieving current directory\n", 40);
}

char	*ft_check_error_execve(char *str)
{
	if (ft_strchr(str, '/'))
	{
		return (" No such file or directory");
	}
	else
		return (" command not found");
}

void	ft_print_error_command(char c, char *str, char *str2)
{
	char	*msg;
	char	*msg_nl;

	if (c == 'r')
		write(2, "ambiguous redirect\n", 19);
	else if (c == 'c')
	{
		if ((str[0] == '\'' || str[0] == '"') && str[2] == '\0')
			write(2, "\0", 1);
		else
		{
			msg = ft_strjoin3(str, ": ", str2);
			msg_nl = ft_strjoin(msg, "\n");
			free(msg);
			(write(2, msg_nl, ft_strlen(msg_nl)), free(msg_nl));
		}
	}
	else if (c == 'b')
	{
		msg = ft_strjoin4(str, ": ", str2, "\n");
		write(2, msg, ft_strlen(msg));
		free(msg);
	}
	else if (c == 'k')
		write(2, str, ft_strlen(str));
}
