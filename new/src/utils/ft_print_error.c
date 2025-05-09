/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:09:45 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/09 10:32:53 by ybahmaz          ###   ########.fr       */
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
		printf("%s : command not found \n", str);
}


