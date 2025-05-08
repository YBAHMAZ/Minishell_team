/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 11:58:18 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/08 16:12:17 by hkhairi          ###   ########.fr       */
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

int	ft_check_error(char	*inp)
{
	int	i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '|' && inp[i + 1] == '|')
			return (ft_print_error('s'), 0);
		if (inp[i] == '|')
		{
			i++;
			if (inp[i] == '\0')
				return (ft_print_error('s'), 0);
			while (inp[i] && inp[i] == ' ')
			{
				if (inp[i + 1] == '|' || inp[i + 1] == '\0')
					return (ft_print_error('s'), 0);
				i++;
			}
			i++;
		}
		i++;
	}
	i = 0;
	while (inp[i])
	{
		if ((inp[i] == '>' && inp[i + 1] == '>' && inp[i + 2] == '>')
			|| (inp[i] == '<' && inp[i + 1] == '<' && inp[i + 2] == '<')
			|| (inp[i] == '>' && inp[i + 1] == '<')
			|| (inp[i] == '<' && inp[i + 1] == '>'))
				return (ft_print_error('s'), 0);
		if (inp[i] == '\'' || inp[i] == '\"')	//*	check quote ' and "
		{
			i++;
			if (!check_quote(inp + i, inp[i - 1], &i))
				return (ft_print_error('s'), 0);
		}
		i++;
	}
	return (1);
}

int	ft_is_token_valid(char *inp)
{
	int	i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '>' || inp[i] == '<')
		{
			i++;
			if (inp[i] == '>' || inp[i] == '<')
				i++;
			while (inp[i] && inp[i] == ' ' && inp[i] != '>' && inp[i] != '<' && inp[i] != '|')
				i++;
			if (!inp[i] || inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
				return (ft_print_error('s') ,0);
		}
		else
			i++;
	}
	return (1);
}

//int main(void)
//{
//	char	inp1[] = "ls << <";
//	printf("result : %d\n", ft_is_token_valid(inp1));
//	return 0;
//}