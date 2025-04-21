/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:09:45 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/18 14:13:38 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_print_error(char *str, char c)
{
	if (c == 'c')			//!	Maybe delete it
		write(2, "Command not found\n", 18);
	else if (c == 's')
		write(2, "Syntax Error\n", 13);
}
