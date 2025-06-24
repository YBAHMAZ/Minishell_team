/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_update_input_len.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 13:12:41 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/27 13:14:50 by ybahmaz          ###   ########.fr       */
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
		else
		{
			i++;
			len++;
		}
	}
	return (len);
}
