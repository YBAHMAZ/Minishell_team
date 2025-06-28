/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_update_input.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 19:20:43 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 19:21:27 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	double_op(char *inp, char *new, int *i, int *j)
{
	if (*i && inp[(*i) - 1] != ' ' && inp[(*i) - 1] != '\t')
		new[(*j)++] = ' ';
	new[(*j)++] = inp[(*i)++];
	new[(*j)++] = inp[(*i)++];
	if (inp[*i] && inp[*i] != ' ' && inp[*i] != '\t')
		new[(*j)++] = ' ';
}

void	single_op(char *inp, char *new, int *i, int *j)
{
	if (*i && inp[(*i) - 1] != ' ' && inp[(*i) - 1] != '\t')
		new[(*j)++] = ' ';
	new[(*j)++] = inp[(*i)++];
	if (inp[*i] && inp[*i] != ' ' && inp[*i] != '\t')
		new[(*j)++] = ' ';
}

void	filling_inside_quote(char *inp, char *new, int *i, int *j)
{
	char	q;

	q = inp[*i];
	new[(*j)++] = inp[(*i)++];
	while (inp[*i] && inp[*i] != q)
	{
		new[*j] = inp[*i];
		(*j)++;
		(*i)++;
	}
	if (q == inp[*i])
		new[(*j)++] = inp[(*i)++];
}

char	*ft_update_input(char *inp)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_update_inp_len(inp) + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	while (inp[i])
	{
		if ((inp[i] == '>' && inp[i + 1] == '>')
			|| (inp[i] == '<' && inp[i + 1] == '<'))
			double_op(inp, new, &i, &j);
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
			single_op(inp, new, &i, &j);
		else if (inp[i] == '\"' || inp[i] == '\'')
			filling_inside_quote(inp, new, &i, &j);
		else
			new[j++] = inp[i++];
	}
	return (new[j] = '\0', new);
}
