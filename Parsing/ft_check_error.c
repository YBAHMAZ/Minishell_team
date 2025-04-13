/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 11:58:18 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/12 14:08:19 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_quote(char *inp, char t)
{
	int i;

	i = 0;
	while (inp[i] != 34 && inp[i] != 39 && inp[i])		//*		" = 34	;	' = 39
	{
		if (inp[i] == ' ')
			return (0);
		i++;
	}
	if (inp[i] == t)
		return (1);
	return (0);
}

int	ft_check_error(char	*inp)
{
	int i;
	
	i = 0;
	while (inp[i])
	{
		if (inp[i] == 34 || inp[i] == 39)	//*	check quote ' and "
		{
			if (!check_quote(inp + i + 1, inp[i]))
				return (ft_print_error(inp, 's'), 0);
			break;
		}
		else if (inp[i] == 92 || inp[i] == 47 || inp[i] == 59)	//*	check \ and / an ;
			return (ft_print_error(inp, 's'), 0);
		i++;
	}	
	return (1);
}

