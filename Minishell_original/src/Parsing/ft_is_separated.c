/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_separated.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 14:51:59 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/23 08:25:11 by ybahmaz          ###   ########.fr       */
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
				|| inp[i + 2] != ' ' && inp[i + 2] != '\t')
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
