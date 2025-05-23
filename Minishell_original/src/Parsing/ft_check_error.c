/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 16:54:53 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/23 08:51:23 by ybahmaz          ###   ########.fr       */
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

static void	skip_inside_quote(int *i, char *inp)
{
	char	q;

	q = inp[*i];
	(*i)++;
	while (inp[*i] && inp[*i] != q)
		(*i)++;
	if (inp[*i] == '\"' || inp[*i] == '\'')
		(*i)++;
}

int	check_pipe(char *inp)
{
	int		i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '|' && inp[i + 1] == '|')
			return (ft_print_error('s'), 0);
		if (inp[i] == '\"' || inp[i] == '\'')
			skip_inside_quote(&i, inp);
		else if (inp[i] == '|')
		{
			if (inp[++i] == '\0')
				return (ft_print_error('s'), 0);
			while (inp[i] && (inp[i] == ' ' || inp[i] == '\t'))
			{
				if (inp[i + 1] == '|' || inp[i + 1] == '\0')
					return (ft_print_error('s'), 0);
				i++;
			}
			i++;
		}
		else
			i++;
	}
	return (1);
}

int	ft_check_error(char	*inp)
{
	int	i;

	if (!check_pipe(inp))
		return (0);
	i = 0;
	while (inp[i])
	{
		if (!ft_is_token_valid(inp))
			return (0);
		if (inp[i] == '\'' || inp[i] == '\"')
		{
			i++;
			if (!check_quote(inp + i, inp[i - 1], &i))
				return (ft_print_error('s'), 0);
		}
		i++;
	}
	return (1);
}

int	check_redirection(char *inp, int *i)
{
	(*i)++;
	if (inp[*i] == '>' || inp[*i] == '<')
		(*i)++;
	while (inp[*i] && inp[*i] == ' ' && inp[*i] != '>'
		&& inp[*i] != '<' && inp[*i] != '|')
		(*i)++;
	if (!inp[*i] || inp[*i] == '>' || inp[*i] == '<' || inp[*i] == '|')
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
			skip_inside_quote(&i, inp);
		else if (inp[i] == '>' || inp[i] == '<')
		{
			if (!check_redirection(inp, &i))
				return (0);
		}
		else
			i++;
	}
	return (1);
}

//int main(void)
//{
//	char	inp1[] = "ls\t\t\t|                                hi \">\"";
//	printf("result : %d\n", ft_check_error(inp1));
//	return 0;
//}