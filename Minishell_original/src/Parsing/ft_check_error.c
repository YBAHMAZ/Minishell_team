/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 16:54:53 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/15 10:45:30 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_redirection(char *inp, int *i)
{
	(*i)++;
	if (inp[*i] == '>' || inp[*i] == '<')
		(*i)++;
	while (inp[*i] && (inp[*i] == ' ' || inp[*i] == '\t') && inp[*i] != '>'
		&& inp[*i] != '<' && inp[*i] != '|')
		(*i)++;
	if (!inp[*i] || inp[*i] == '>' || inp[*i] == '<' || inp[*i] == '|')
		return (ft_print_error('s'), 0);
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

//int main(void)
//{
//	char	inp1[] = "ls\t\t\t|                                hi \">\"";
//	printf("result : %d\n", ft_check_error(inp1));
//	return 0;
//}