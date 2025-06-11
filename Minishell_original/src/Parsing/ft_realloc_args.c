/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc_args.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 06:15:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/11 18:32:14 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	count_args(t_command *cmd, t_expand *exp)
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
			len++;	//@	counts the number of arguments
		sub = 0;
		spec = exp->spec;
		while (spec)
		{
			sub++;
			i = -1;
			while (spec->str_spec[++i])
				len++;	//@	counts the number of arguments
			spec = spec->next;				
		}
		
		tmp = tmp->next;
	}
	return (len - sub);
}

int ft_realloc_args(t_command *cmd, t_expand *exp)
{
    char	**new;
    int		len;
	int		i;
	int		j;
	int		s;
	t_spec	*spec;
	
	len = count_args(cmd, exp);
	//printf("len = %d\n", len);
    new = malloc(sizeof(char *) * (len + 1));
    if (!new)
        return (0);
	while (cmd)
	{
		
		spec = exp->spec;
		//printf("index = %d\n", spec->index);
		i = 0;
		j = 0;
		while (i < len)
		{
			//printf("i = %d\nindex", i);
			if (spec && i == spec->index)
			{
				s = -1;
				while (spec->str_spec[++s])
				{
					new[i] = ft_strdup(spec->str_spec[s]);
					if (!new[i])
						return (0);	
					i++;
				}
				j++;
				spec = spec->next;
			}
			else
			{
				if (cmd->args[j])
				{
					//printf("i = %d\n", i);
					new[i] = ft_strdup(cmd->args[j]);
					if (!new[i])
						return (0);
					j++;
				}
				i++;
			}
			//printf("ii\n");
		}
		new[i] = NULL;
		ft_free_array(cmd->args);
		cmd->args = new;
		cmd = cmd->next;
	}
    return (1);
}
