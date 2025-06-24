/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_token_quote_pipe.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 08:29:11 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/20 14:13:50 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_quote(char *inp, char t, int *i)
{
	int	j;

	j = 0;
	while (inp[j] != t && inp[j])
	{
		j++;
		(*i)++;
	}
	if (inp[j] == t)
		return (1);
	return (0);
}

void	ft_skip_inside_quote(int *i, char *inp)
{
	char	q;

	q = inp[*i];
	(*i)++;
	while (inp[*i] && inp[*i] != q)
		(*i)++;
	if (inp[*i] == '\"' || inp[*i] == '\'')
		(*i)++;
}

static int	next_phase(char *inp)
{
	int	i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '|' && inp[i + 1] == '|')
			return (0);
		if (inp[i] == '\"' || inp[i] == '\'')
			ft_skip_inside_quote(&i, inp);
		else if (inp[i] == '|')
		{
			if (inp[++i] == '\0')
				return (0);
			while (inp[i] && (inp[i] == ' ' || inp[i] == '\t'))
			{
				if (inp[i + 1] == '|' || inp[i + 1] == '\0')
					return (0);
				i++;
			}
			i++;
		}
		else
			i++;
	}
	return (1);
}

int	check_pipe(char *inp)
{
	int		i;

	if (inp[0] == '|')
		return (ft_print_error('s'), 0);
	i = 0;
	while (inp[i] && (inp[i] == ' ' || inp[i] == '\t'))
	{
		if (inp[i + 1] == '|')
			return (ft_print_error('s'), 0);
		i++;
	}
	if (!next_phase(inp))
		return (ft_print_error('s'), 0);
	return (1);
}

int	ft_is_token_valid(char *inp)
{
	int		i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '\"' || inp[i] == '\'')
			ft_skip_inside_quote(&i, inp);
		else if (inp[i] == '>' || inp[i] == '<')
		{
			if ((inp[i] == '>' && inp[i + 1] == '<')
				|| (inp[i] == '<' && inp[i + 1] == '>'))
				return (ft_print_error('s'), 0);
			if (!check_redirection(inp, &i))
				return (0);
		}
		else
			i++;
	}
	return (1);
}
