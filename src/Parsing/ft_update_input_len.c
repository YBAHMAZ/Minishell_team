/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_update_input_len.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 13:12:41 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 09:15:56 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	double_op_len(char *inp, int *i)
{
	int	len;

	len = 0;
	if (*i && inp[(*i) - 1] != ' ' && inp[(*i) - 1] != '\t')
		len++;
	len += 2;
	(*i) += 2;
	if (inp[*i] && inp[*i] != ' ' && inp[*i] != '\t')
		len++;
	return (len);
}

int	single_op_len(char *inp, int *i)
{
	int	len;

	len = 0;
	if (*i && inp[(*i) - 1] != ' ' && inp[(*i) - 1] != '\t')
		len++;
	len++;
	(*i)++;
	if (inp[*i] && inp[*i] != ' ' && inp[*i] != '\t')
		len++;
	return (len);
}

static void	count_inside_quote(char *inp, int *i, int *len)
{
	char	q;

	q = inp[*i];
	(*i)++;
	(*len)++;
	while (inp[*i] && inp[*i] != q)
	{
		(*len)++;
		(*i)++;
	}
	if (q == inp[*i])
	{
		(*len)++;
		(*i)++;
	}
}

int	ft_update_inp_len(char *inp)
{
	int	len;
	int	i;

	i = 0;
	len = 0;
	while (inp[i])
	{
		if ((inp[i] == '>' && inp[i + 1] == '>')
			|| (inp[i] == '<' && inp[i + 1] == '<'))
			len += double_op_len(inp, &i);
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
			len += single_op_len(inp, &i);
		else if (inp[i] == '\'' || inp[i] == '\"')
			count_inside_quote(inp, &i, &len);
		else
		{
			i++;
			len++;
		}
	}
	return (len);
}
