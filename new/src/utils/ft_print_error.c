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
		write(2, "export: Not valid identifier\n", 29);
}



void	ft_print_error_command(char c, char *str)
{
	if (c == 'c')
	{
		write(2, str, ft_strlen(str));
		write(2, ": ", 2);
		perror(NULL);
	}
	if (c == 'b')
	{
		write(2, str, ft_strlen(str));
		write(2, ": ", 2);
		perror(NULL);
	}
}


