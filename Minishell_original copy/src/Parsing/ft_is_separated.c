/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_separated.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 14:51:59 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/13 18:06:40 by hkhairi          ###   ########.fr       */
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
		else
			new[j++] = inp[i++];
	}
	return (new[j] = '\0', new);
}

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

//int main()
//{
//	char inp[] = "ls\t>>\thi";
//	printf("Before: %s\n", inp);
//	if (!ft_is_separated(inp))
//	{
//		char *update_inp = ft_update_input(inp);
//		if (update_inp == NULL)
//			return (1);
//		printf("After : %s\n", update_inp);
//	}
//	return 0;
//}
