/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc_args.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 06:15:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/11 06:55:57 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int count_args(t_command *cmd)
{
	int			len;
	int			i;
	int			sub;
	t_command	*tmp;
	t_spec		*spec;

	len = 0;
	tmp = cmd;
	while (tmp)
	{
		i = -1;
		while (tmp->args[++i])
			len++;	//*	counts the number of arguments
		sub = 0;
		spec = tmp->spec;
		while (spec)
		{
			sub++;
			i = -1;
			while (spec->str_spec[++i])
				len++;	//*	counts the number of arguments
			spec = spec->next;				
		}
		
		tmp = tmp->next;
	}
	return (len - sub);
}

int ft_realloc_args(t_command *cmd)
{
    char    **new;
    int		len = count_args(cmd);

	printf("len : %d\n", len);
    new = malloc(sizeof(char *) * (len + 1));
    if (!new)
        return (0);
    return (1);
}
