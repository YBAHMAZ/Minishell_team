/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_separated.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 14:51:59 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 19:22:42 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	skip_inside_quote(int *i, char *inp)
{
	char	q;

	q = inp[*i];
	(*i)++;
	while (inp[*i] && inp[*i] != q)
		(*i)++;
}

int	ft_is_separated(char *inp)
{
	int		i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '\"' || inp[i] == '\'')
			skip_inside_quote(&i, inp);
		else if ((inp[i] == '>' && inp[i + 1] == '>')
			|| (inp[i] == '<' && inp[i + 1] == '<'))
		{
			if ((i > 0 && inp[i - 1] != ' ' && inp[i - 1] != '\t')
				|| (inp[i + 2] != ' ' && inp[i + 2] != '\t'))
				return (0);
			i++;
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			if ((i > 0 && inp[i - 1] != ' ' && inp[i - 1] != '\t')
				|| (inp[i + 1] != ' ' && inp[i + 1] != '\t'))
				return (0);
		}
		if (inp[i] == '\"' || inp[i] == '\'' || inp[i])
			i++;
	}
	return (1);
}
