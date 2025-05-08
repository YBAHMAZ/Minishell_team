/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:09:45 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/08 15:31:32 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	ft_print_error(char c)
{
	if (c == 'c')			//!	Maybe delete it
		write(2, "Command not found\n", 18);
	else if (c == 's')
		write(2, "Syntax Error\n", 13);
}


void	ft_print_error_command(char c, char *str)
{
	if (c == 'c')
		printf("%s : command not found \n", str);
}


